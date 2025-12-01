# Secure network communication

## What is this project?

This project includes three interesting questions on applied crytography. This project requires OpenSSL and PQClean library, which are open-sourced.

https://github.com/openssl/openssl.git
https://github.com/PQClean/PQClean.git

Please kindly install and modify the directory in Makefile regarding your local environment.

## The performance of the encryption algorithms

The first question is about the performance of RSA public encrypt, AES encrypt, and PQCLEAN KYBER512 CLEAN crypto functions. I ran 1000000 times for each of them. I have set three targets in Makefile to do the work, aes_test, rsa_test, kyber_test. Simply run `make` in the same directory of aes_test.c, rsa_test.c, and kyber_test.c And then run `./aes_test`, `./rsa_test`, `./kyber_test`I have saved the results I got previously in aes.txt, rsa.txt, kyber.txt, for your convenience.

## AES encryption mode

The second question is about two AES encryption mode, namely ECB and CBC. Here is an image in the PPM format. Please separate the header and body first.

`head -n 3 penguin.PPM > header.txt`
`tail -n +4 penguin.PPM > body.bin`

After that, encrypt the header and body sections and reconstruct the image, using ECB and CBC respectively.

`openssl enc -aes-128-ecb -nosalt -pass pass:"A" -in body.bin -out enc_body.bin`
`cat header.txt enc_body.bin > ecb_penguin.ppm`

Replace ecb with cbc when examining the CBC mode.

## Secure communication with RSA, Quantum secure communication with Kyber

I have set up the secure communication with RSA in target p3 (corresponding code in client.c). Simply run `./p3` would do the job.

The communication protocol is that the server would send a public key, and then the client would send an AES key encrypted with the public key back to the server. The server would send a message encrypted by the AES key from the client; the client receives the secret message

I have set up the quantum secure communication with kyber in target p4. Run `make p4` and `./p4`.

The communication protocol is that the client generates a Kyber key pair and sends its public key to the server. The server encapsulates a shared secret using the client's public key and sends back the ciphertext. The client decapsulates the ciphertext with its private key to obtain the same shared secret. Finally, the server sends an AES-encrypted secret message, which the client decrypts using the shared secret as the AES key.
