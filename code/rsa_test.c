#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>
#include "timer.h"
#include <stdio.h>
#include <stdint.h>

#define N 1000000  // try with 100

// static inline uint64_t now_ns() {
//     struct timespec ts;
//     clock_gettime(CLOCK_MONOTONIC, &ts);
//     return (uint64_t) ts.tv_sec * 1000000000ull + ts.tv_nsec;
// }

int main() {
    int ret;
    RSA *rsa = RSA_new();
    BIGNUM *bn = BN_new();
    BN_set_word(bn, RSA_F4);  

    //  3072-bit RSA key (equivalent to ~128-bit symmetric security)
    ret = RSA_generate_key_ex(rsa, 3072, bn, NULL);
    if (ret != 1) {
        fprintf(stderr, "RSA key generation failed\n");
        ERR_print_errors_fp(stderr);
        return -1;
    }

    unsigned char input[16] = "plaintext123456";  
    unsigned char output[4096];                   
    uint64_t times[N];

    // calculate encryption time
    for (int i = 0; i < N; i++) {
        uint64_t t1 = timer_start();
        int outlen = RSA_public_encrypt(
            16,                      
            input,                   
            output,                  
            rsa,                     
            RSA_PKCS1_OAEP_PADDING   
        );
        uint64_t t2 = timer_stop();

        if (outlen == -1) {
            fprintf(stderr, "RSA_public_encrypt failed at iteration %d\n", i);
            ERR_print_errors_fp(stderr);
            break;
        }

        times[i] = t2 - t1;
    }

    FILE *f = fopen("rsa.txt", "w");
    if (!f) {
        perror("fopen");
        return -1;
    }
    for (int i = 0; i < N; i++) {
        fprintf(f, "%llu\n", (unsigned long long) times[i]);
    }
    fclose(f);

    RSA_free(rsa);
    BN_free(bn);

    return 0;
}
