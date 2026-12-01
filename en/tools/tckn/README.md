# tckn

[Türkçe](../../../tr/araclar/tckn/README.md)

Checks Turkish national ID numbers (T.C. Kimlik No) and generates valid
ones for test data. One C99 file, no dependencies.

## Build

```sh
make          # or: cc -std=c99 -O2 tckn.c -o tckn
make test
```

## Use

```sh
$ ./tckn check 10000000146 12345678901
10000000146: valid
12345678901: invalid: 10th digit does not match

$ ./tckn gen 3                 # random, valid numbers for seeding a test database
$ ./tckn check < numbers.txt   # one number per line, e.g. a column exported from Excel
```

The exit status is 0 when every number is valid and 1 otherwise, so it fits
in shell scripts:

```sh
./tckn check "$TCNO" > /dev/null || echo "please check the ID number"
```

Set `TCKN_SEED` to get the same numbers on every run, which keeps test
fixtures stable:

```sh
TCKN_SEED=42 ./tckn gen 100 > fixtures/tckn.txt
```

## How the check works

The first digit cannot be 0, and the last two digits are computed from the
first nine:

```
d10 = ((d1 + d3 + d5 + d7 + d9) * 7 - (d2 + d4 + d6 + d8)) mod 10
d11 = (d1 + d2 + ... + d10) mod 10
```

A number that passes is only well formed; it does not mean a person with
that number exists. Never use generated numbers in place of a real identity.
