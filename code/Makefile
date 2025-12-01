CC = gcc

# Uncomment the line below to run on Linux
# OPENSSL = /usr  
# Comment the line below to run on Linux
OPENSSL = /opt/homebrew/opt/openssl@3

# Kyber512 directory
KYBER = ../../handout/kyber512

KEXTRAS = $(KYBER)/fips202.c $(KYBER)/randombytes.c

# Comment the line below to run on Linux
CFLAGS = -I$(OPENSSL)/include -I$(KYBER)
# Uncomment the line below to run on Linux
# LDFLAGS = -L$(OPENSSL)/lib -lcrypto -ldl    
LDFLAGS = -L$(OPENSSL)/lib -lcrypto

TARGETS = aes_test rsa_test kyber_test p3

all: $(TARGETS)

p1: aes_test rsa_test kyber_test

# AES 
aes_test: aes_test.c
	$(CC) $(CFLAGS) aes_test.c timer.c -o aes_test $(LDFLAGS)

# RSA 
rsa_test: rsa_test.c
	$(CC) $(CFLAGS) rsa_test.c timer.c -o rsa_test $(LDFLAGS)

# Kyber 
kyber_test: kyber_test.c
	$(CC) $(CFLAGS) -L$(KYBER) kyber_test.c timer.c -o kyber_test \
	    $(KYBER)/libkyber512_clean.a $(KEXTRAS) $(LDFLAGS)

p3: client.c
	$(CC) $(CFLAGS) client.c server.c -o p3 $(LDFLAGS)

p4: clien_kyber.c
	$(CC) $(CFLAGS) clien_kyber.c -o p4 $(LDFLAGS) -L$(KYBER) \
	    $(KYBER)/libkyber512_clean.a $(KEXTRAS)

clean:
	rm -f $(TARGETS) *.txt
