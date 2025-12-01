#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include "server.h"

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

#define PORT 12000
#define ADDR "10.188.58.133"

AES_KEY *expanded;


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

    // Receive and read the size of the public key
    int publicKeySize;
    if(!ReadBytes(sock, (char*)&publicKeySize, sizeof(publicKeySize))) {
        printf("unable to read public key size\n");
        return 1;
    };

    // Read the public key
    char *pubKeyBuf = malloc(publicKeySize+1);
    if(!ReadBytes(sock, pubKeyBuf, publicKeySize)) {
        printf("unable to read public key\n");
        free(pubKeyBuf);
        return 1;
    }
    // pubKeyBuf[publicKeySize] = '\0';
    printf("Received server public key:\n%s\n", pubKeyBuf);

    // Generate random 16-byte secret
    unsigned char aesKey[16];
    RAND_bytes(aesKey, sizeof(aesKey));

    printf("Generated AES key: ");
    for (int i=0;i<16;i++) 
        printf("%02x ", aesKey[i]);
    printf("\n");

    // Encrypt the AES key with the server's public key

    int i;
    unsigned char encryptedPubbuf[512];
    i = public_encrypt(aesKey, 16, pubKeyBuf, encryptedPubbuf); // i = public_encrypt(aesKey, 16, (unsigned char*)pubKeyBuf, encryptedPubbuf);
    if (i == -1) {
        printf("public_encrypt failed\n");
        // free(pubKeyBuf);
        return 1;
    }

    // Send the size of the encrypted AES key
    WriteBytes(sock, (char*)&i, sizeof(i));
    WriteBytes(sock, (char*)encryptedPubbuf, i);

    // Receive the encrypted secret from the server
    unsigned char encSecret[16];
    if(!ReadBytes(sock, (char*)encSecret, 16)) {
        printf("unable to read encrypted secret\n");
        // free(pubKeyBuf);
        return 1;
    }

    // Decrypt the secret using the AES key
    unsigned char decrypted[16];
    expanded = (AES_KEY *)malloc(sizeof(AES_KEY));

    AES_set_decrypt_key(aesKey, 128, expanded);

    AES_decrypt(encSecret, decrypted, expanded);  

    // printf the decrypted secret
    printf("Decrypted secret: ");
    for (int i=0;i<16;i++) printf("%02x ", decrypted[i]);
    printf("\n");

    free(expanded);
    free(pubKeyBuf);
    close(sock);
    return 0;
}