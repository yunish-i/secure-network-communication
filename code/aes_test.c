#include <openssl/aes.h>
#include "timer.h"
#include <stdio.h>
#include <stdint.h>

#define N 1000000

// static inline uint64_t now_ns() {
//     struct timespec ts;
//     clock_gettime(CLOCK_MONOTONIC, &ts);
//     return (uint64_t) ts.tv_sec * 1000000000ull + ts.tv_nsec;
// }

int main() {
    AES_KEY enc_key;
    unsigned char key[16] = "1234567890abcdef";
    unsigned char input[16] = "plaintext123456";
    unsigned char output[16];
    uint64_t times[N];

    AES_set_encrypt_key(key, 128, &enc_key);

    for (int i = 0; i < N; i++) {
        uint64_t t1 = timer_start();
        AES_encrypt(input, output, &enc_key);
        uint64_t t2 = timer_stop();
        times[i] = t2 - t1;
    }

    FILE *f = fopen("aes.txt", "w");
    for (int i = 0; i < N; i++) fprintf(f, "%llu\n", (unsigned long long) times[i]);
    fclose(f);

    return 0;
}
