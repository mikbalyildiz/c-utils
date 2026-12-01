/*
 * tckn - T.C. Kimlik numaralarını doğrular ve test için geçerli numara üretir.
 *
 *     tckn check 10000000146 12345678901
 *     tckn check < numaralar.txt
 *     tckn gen 5
 *
 * T.C. Kimlik No 11 hanelidir ve asla 0 ile başlamaz. Son iki hane kontrol
 * haneleridir:
 *
 *     d10 = ((d1 + d3 + d5 + d7 + d9) * 7 - (d2 + d4 + d6 + d8)) mod 10
 *     d11 = (d1 + d2 + ... + d10) mod 10
 *
 * Kontrolden geçmek yalnızca numaranın doğru biçimli olduğunu gösterir,
 * gerçek bir kişiye ait olduğunu değil. Üretilen numaralar test verisi içindir.
 *
 * Copyright (c) 2026 Muhammet Ikbal Yildiz
 * SPDX-License-Identifier: MIT
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TCKN_LEN 11

/* Bir numaranın reddedilme nedenleri, denetlendikleri sırayla. */
enum tckn_error {
    TCKN_OK,
    TCKN_BAD_LENGTH,
    TCKN_NOT_DIGITS,
    TCKN_LEADING_ZERO,
    TCKN_BAD_DIGIT10,
    TCKN_BAD_DIGIT11
};

static const char *error_text(enum tckn_error e)
{
    switch (e) {
    case TCKN_OK:           return "geçerli";
    case TCKN_BAD_LENGTH:   return "geçersiz: 11 haneli olmalı";
    case TCKN_NOT_DIGITS:   return "geçersiz: rakam olmayan karakter içeriyor";
    case TCKN_LEADING_ZERO: return "geçersiz: 0 ile başlayamaz";
    case TCKN_BAD_DIGIT10:  return "geçersiz: 10. hane tutmuyor";
    case TCKN_BAD_DIGIT11:  return "geçersiz: 11. hane tutmuyor";
    }
    return "geçersiz";
}

/* İlk dokuz haneden iki kontrol hanesini hesaplar. */
static void check_digits(const int d[9], int *d10, int *d11)
{
    int odd = d[0] + d[2] + d[4] + d[6] + d[8];
    int even = d[1] + d[3] + d[5] + d[7];
    int sum = 0;
    int i;

    /* Fark negatif olabilir; sonucu 0..9 aralığında tut. */
    *d10 = ((odd * 7 - even) % 10 + 10) % 10;
    for (i = 0; i < 9; i++)
        sum += d[i];
    *d11 = (sum + *d10) % 10;
}

static enum tckn_error tckn_check(const char *s)
{
    int d[TCKN_LEN];
    int d10, d11;
    int i;

    if (strlen(s) != TCKN_LEN)
        return TCKN_BAD_LENGTH;
    for (i = 0; i < TCKN_LEN; i++) {
        if (!isdigit((unsigned char)s[i]))
            return TCKN_NOT_DIGITS;
        d[i] = s[i] - '0';
    }
    if (d[0] == 0)
        return TCKN_LEADING_ZERO;

    check_digits(d, &d10, &d11);
    if (d[9] != d10)
        return TCKN_BAD_DIGIT10;
    if (d[10] != d11)
        return TCKN_BAD_DIGIT11;
    return TCKN_OK;
}

/* xorshift64: küçük, hızlı ve test verisi için yeterince iyi. Gizli bilgi için değil. */
static unsigned long long rng_state;

static unsigned rng_next(unsigned bound)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return (unsigned)(rng_state % bound);
}

/* `out` içine rastgele geçerli bir numara ve sonlandırıcı NUL yazar. */
static void tckn_generate(char out[TCKN_LEN + 1])
{
    int d[9];
    int d10, d11;
    int i;

    d[0] = 1 + (int)rng_next(9);
    for (i = 1; i < 9; i++)
        d[i] = (int)rng_next(10);
    check_digits(d, &d10, &d11);

    for (i = 0; i < 9; i++)
        out[i] = (char)('0' + d[i]);
    out[9] = (char)('0' + d10);
    out[10] = (char)('0' + d11);
    out[11] = '\0';
}

/* stdin'den okunan satırın etrafındaki boşluk, sekme ve satır sonunu siler. */
static char *trim(char *s)
{
    char *end;

    while (isspace((unsigned char)*s))
        s++;
    end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1]))
        *--end = '\0';
    return s;
}

static int report(const char *s)
{
    enum tckn_error e = tckn_check(s);
    printf("%s: %s\n", s, error_text(e));
    return e == TCKN_OK;
}

static int cmd_check(int argc, char **argv)
{
    int all_valid = 1;
    int i;

    if (argc > 0) {
        for (i = 0; i < argc; i++)
            all_valid &= report(argv[i]);
    } else {
        char line[256];
        while (fgets(line, sizeof line, stdin)) {
            char *s = trim(line);
            if (*s != '\0')
                all_valid &= report(s);
        }
    }
    return all_valid ? 0 : 1;
}

static int cmd_gen(int argc, char **argv)
{
    char buf[TCKN_LEN + 1];
    long count = 1;
    char *end;
    long i;

    if (argc > 0) {
        count = strtol(argv[0], &end, 10);
        if (*end != '\0' || count < 1 || count > 1000000) {
            fprintf(stderr, "tckn: adet 1 ile 1000000 arasında olmalı\n");
            return 2;
        }
    }
    for (i = 0; i < count; i++) {
        tckn_generate(buf);
        puts(buf);
    }
    return 0;
}

static void usage(FILE *out)
{
    fputs("kullanım: tckn check [NUMARA...]   numaraları doğrular (numara verilmezse stdin'den okur)\n"
          "          tckn gen [ADET]          ADET kadar rastgele geçerli numara yazar (varsayılan 1)\n"
          "\n"
          "Her çalıştırmada aynı çıktıyı almak için TCKN_SEED değişkenine bir sayı verin.\n"
          "Çıkış kodu: 0 hepsi geçerli, 1 bazıları geçersiz, 2 kullanım hatası.\n", out);
}

int main(int argc, char **argv)
{
    const char *seed = getenv("TCKN_SEED");

    rng_state = seed ? strtoull(seed, NULL, 10) : (unsigned long long)time(NULL);
    rng_state = rng_state * 2654435761ULL + 0x9E3779B97F4A7C15ULL;
    if (rng_state == 0)
        rng_state = 1;

    if (argc >= 2 && strcmp(argv[1], "check") == 0)
        return cmd_check(argc - 2, argv + 2);
    if (argc >= 2 && strcmp(argv[1], "gen") == 0)
        return cmd_gen(argc - 2, argv + 2);
    if (argc >= 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        usage(stdout);
        return 0;
    }
    usage(stderr);
    return 2;
}
