CC     ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean

all: tckn

tckn: tckn.c
	$(CC) $(CFLAGS) tckn.c -o $@

# Bilinen birkaç cevap, ardından üretilen 1000 numara tekrar doğrulayıcıya verilir.
test: tckn
	./tckn check 10000000146
	! ./tckn check 10000000147
	! ./tckn check 00000000146
	! ./tckn check 1000000014
	! ./tckn check 1000000014a
	TCKN_SEED=42 ./tckn gen 1000 | ./tckn check > /dev/null
	@echo "tckn: tüm testler geçti"

clean:
	rm -f tckn
