#include <stdio.h>
#include <stdint.h>
#include "timer.h"
#include <string.h>
#include "api.h"   // from Kyber512 

#define N 1000000 // test with 1000

// timer
// static inline uint64_t now_ns() {
//     struct timespec ts;
//     clock_gettime(CLOCK_MONOTONIC, &ts);
//     return (uint64_t) ts.tv_sec * 1000000000ull + ts.tv_nsec;
// }

int main() {
    uint8_t pk[PQCLEAN_KYBER512_CLEAN_CRYPTO_PUBLICKEYBYTES];
    uint8_t sk[PQCLEAN_KYBER512_CLEAN_CRYPTO_SECRETKEYBYTES];
    uint8_t ct[PQCLEAN_KYBER512_CLEAN_CRYPTO_CIPHERTEXTBYTES];
    uint8_t ss[PQCLEAN_KYBER512_CLEAN_CRYPTO_BYTES];

    // generate keypair
    if (PQCLEAN_KYBER512_CLEAN_crypto_kem_keypair(pk, sk) != 0) {
        fprintf(stderr, "Kyber keypair generation failed\n");
        return -1;
    }

    uint64_t times[N];

    // calculate encapsulation time
    for (int i = 0; i < N; i++) {
        uint64_t t1 = timer_start();
        int ret = PQCLEAN_KYBER512_CLEAN_crypto_kem_enc(ct, ss, pk);
        uint64_t t2 = timer_stop();

        if (ret != 0) {
            fprintf(stderr, "Kyber encapsulation failed at iteration %d\n", i);
            break;
        }

        times[i] = t2 - t1;
    }

    // save results
    FILE *f = fopen("kyber.txt", "w");
    if (!f) {
        perror("fopen");
        return -1;
    }
    for (int i = 0; i < N; i++) {
        fprintf(f, "%llu\n", (unsigned long long) times[i]);
    }
    fclose(f);

    return 0;
}
