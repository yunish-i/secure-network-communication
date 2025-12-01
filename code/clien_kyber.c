#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include "server.h"
#include "api.h"   // from Kyber512

#include <openssl/pem.h>
#include <openssl/ssl.h>
#include <openssl/rsa.h>
#include <openssl/evp.h>
#include <openssl/bio.h>
#include <openssl/err.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 13000
#define ADDR "10.188.58.133"

AES_KEY *expanded;

/**
 * Set a read timeout.
 *
 * @param sk Socket.
 * @return True if successful.
 */
bool SetReadTimeout(const int sk)
{
  struct timeval tv;
  tv.tv_sec = 5;
  tv.tv_usec = 0;
  if (setsockopt(sk, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0)
  {
    printf("unable to set read timeout\n");
    return false;
  }

  return true;
}

/**
 * Read n bytes.
 *
 * @param sk Socket.
 * @param buf Buffer.
 * @param n Number of bytes to read.
 * @return True if successful.
 */
bool ReadBytes(const int sk, char *buf, const size_t n)
{
  char *ptr = buf;
  while (ptr < buf + n)
  {
    if (!SetReadTimeout(sk))
    {
      return false;
    }

    int ret = recv(sk, ptr, ptr - buf + n, 0); // recv(sk, ptr, buf + n - ptr, 0);
    if (ret <= 0)
    {
      //LOG(ERROR) << "unable to receive on socket";
      return false;
    }

    ptr += ret;
  }

  return true;
}

/**
 * Write n bytes.
 *
 * @param sk Socket.
 * @param buf Buffer.
 * @param n Number of bytes to write.
 * @return True if successful.
 */
bool WriteBytes(const int sk, const char *buf, const size_t n)
{
  char *ptr = buf;
  while (ptr < buf + n)
  {
    int ret = send(sk, ptr, n - (ptr - buf), 0);
    if (ret <= 0)
    {
      printf("unable to send on socket\n");
      return false;
    }

    ptr += ret;
  }

  return true;
}

int main() {

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, ADDR, &serverAddr.sin_addr); 

    if (connect(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("connect");
        return 1;
    }



    // Generate Kyber keypair
    uint8_t pk[PQCLEAN_KYBER512_CLEAN_CRYPTO_PUBLICKEYBYTES];
    uint8_t sk[PQCLEAN_KYBER512_CLEAN_CRYPTO_SECRETKEYBYTES];
    PQCLEAN_KYBER512_CLEAN_crypto_kem_keypair(pk, sk);

    //Send to server
    int pk_size = PQCLEAN_KYBER512_CLEAN_CRYPTO_PUBLICKEYBYTES;
    WriteBytes(sock, (char*)&pk_size, sizeof(pk_size));
    WriteBytes(sock, (char*)pk, pk_size);



    // Read AES key from server
    int ct_size;
    ReadBytes(sock, (char*)&ct_size, sizeof(ct_size));
    unsigned char ct[ct_size];
    ReadBytes(sock, (char*)ct, ct_size);

    // Decrypt the AES key using Kyber
    unsigned char shared_secret[PQCLEAN_KYBER512_CLEAN_CRYPTO_BYTES]; // 
    PQCLEAN_KYBER512_CLEAN_crypto_kem_dec(shared_secret, ct, sk);

    // Expand the AES key
    expanded = (AES_KEY *)malloc(sizeof(AES_KEY));
    AES_set_decrypt_key(shared_secret, 128, expanded);


    unsigned char encSecret[16];
    ReadBytes(sock, (char*)encSecret, 16);

    unsigned char decrypted[16];
    AES_decrypt(encSecret, decrypted, expanded);


    // printf the decrypted secret
    printf("Decrypted secret: ");
    for (int i=0;i<16;i++) printf("%02x ", decrypted[i]);
    printf("\n");

    free(expanded);
    close(sock);
    return 0;
}