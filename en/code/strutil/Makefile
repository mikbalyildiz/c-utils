CC      ?= cc
CFLAGS  ?= -std=c99 -Wall -Wextra -Wpedantic -Werror -O2
SANITIZE = -fsanitize=address,undefined -fno-omit-frame-pointer -g

SRC  = src/strutil.c
LIB  = build/libstrutil.a
TEST = build/test_strutil

.PHONY: all test check example clean

all: $(LIB)

build:
	mkdir -p build

build/strutil.o: $(SRC) include/strutil.h | build
	$(CC) $(CFLAGS) -Iinclude -c $(SRC) -o $@

$(LIB): build/strutil.o
	ar rcs $@ $^

$(TEST): tests/test_strutil.c $(SRC) include/strutil.h tests/test.h | build
	$(CC) $(CFLAGS) $(SANITIZE) -Iinclude tests/test_strutil.c $(SRC) -o $@

test: $(TEST)
	./$(TEST)

check: test

example: $(LIB)
	$(CC) $(CFLAGS) -Iinclude examples/demo.c $(LIB) -o build/demo
	./build/demo

clean:
	rm -rf build
