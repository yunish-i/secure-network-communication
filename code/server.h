#ifndef SERVER_H
#define SERVER_H

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>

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

extern int padding;

RSA *createRSA(unsigned char *key, int public);

int public_encrypt(unsigned char *data, int data_len, unsigned char *key, unsigned char *encrypted);

int private_decrypt(unsigned char *enc_data, int data_len, unsigned char *key, unsigned char *decrypted);

int private_encrypt(unsigned char *data, int data_len, unsigned char *key, unsigned char *encrypted);

int public_decrypt(unsigned char *enc_data, int data_len, unsigned char *key, unsigned char *decrypted);

bool SetReadTimeout(const int sk);
bool ReadBytes(const int sk, char *buf, const size_t n);
bool WriteBytes(const int sk, const char *buf, const size_t n);

#endif