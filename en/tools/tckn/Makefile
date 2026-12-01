CC     ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean

all: tckn

tckn: tckn.c
	$(CC) $(CFLAGS) tckn.c -o $@

# A few known answers, then 1000 generated numbers fed back into the checker.
test: tckn
	./tckn check 10000000146
	! ./tckn check 10000000147
	! ./tckn check 00000000146
	! ./tckn check 1000000014
	! ./tckn check 1000000014a
	TCKN_SEED=42 ./tckn gen 1000 | ./tckn check > /dev/null
	@echo "tckn: all tests passed"

clean:
	rm -f tckn
