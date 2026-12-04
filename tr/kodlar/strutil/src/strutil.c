/*
 * strutil.c - strutil.h gerçekleştirimi
 *
 * Copyright (c) 2026 Muhammet Ikbal Yildiz
 * SPDX-License-Identifier: MIT
 */
#include "strutil.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* isspace() ve benzerleri unsigned char ile gösterilebilen bir int alır,
 * bu yüzden her çağrı bu dönüşümden geçer. */
#define UCH(c) ((unsigned char)(c))

/* ------------------------------------------------------------------ */
/* Boşluklar ve arama                                                  */
/* ------------------------------------------------------------------ */

char *str_ltrim(char *s)
{
    if (s == NULL)
        return NULL;

    size_t start = 0;
    while (s[start] != '\0' && isspace(UCH(s[start])))
        start++;

    if (start > 0)
        memmove(s, s + start, strlen(s + start) + 1);
    return s;
}

char *str_rtrim(char *s)
{
    if (s == NULL)
        return NULL;

    size_t len = strlen(s);
    while (len > 0 && isspace(UCH(s[len - 1])))
        len--;
    s[len] = '\0';
    return s;
}

char *str_trim(char *s)
{
    return str_ltrim(str_rtrim(s));
}

bool str_starts_with(const char *s, const char *prefix)
{
    if (s == NULL || prefix == NULL)
        return false;
    return strncmp(s, prefix, strlen(prefix)) == 0;
}

bool str_ends_with(const char *s, const char *suffix)
{
    if (s == NULL || suffix == NULL)
        return false;

    size_t len = strlen(s);
    size_t suffix_len = strlen(suffix);
    if (suffix_len > len)
        return false;
    return memcmp(s + len - suffix_len, suffix, suffix_len) == 0;
}

bool str_contains(const char *s, const char *needle)
{
    return str_index_of(s, needle) >= 0;
}

long str_index_of(const char *s, const char *needle)
{
    if (s == NULL || needle == NULL)
        return -1;

    const char *hit = strstr(s, needle);
    return hit ? (long)(hit - s) : -1;
}

long str_last_index_of(const char *s, const char *needle)
{
    if (s == NULL || needle == NULL)
        return -1;

    size_t len = strlen(s);
    size_t needle_len = strlen(needle);
    if (needle_len > len)
        return -1;

    for (size_t i = len - needle_len + 1; i-- > 0;) {
        if (memcmp(s + i, needle, needle_len) == 0)
            return (long)i;
    }
    return -1;
}

size_t str_count(const char *s, const char *needle)
{
    if (s == NULL || needle == NULL || *needle == '\0')
        return 0;

    size_t count = 0;
    size_t needle_len = strlen(needle);
    for (const char *p = strstr(s, needle); p != NULL; p = strstr(p + needle_len, needle))
        count++;
    return count;
}

bool str_is_blank(const char *s)
{
    if (s == NULL)
        return true;
    for (; *s != '\0'; s++) {
        if (!isspace(UCH(*s)))
            return false;
    }
    return true;
}

char *str_strip_chars(char *s, const char *chars)
{
    if (s == NULL || chars == NULL)
        return s;

    char *write = s;
    for (const char *read = s; *read != '\0'; read++) {
        if (strchr(chars, *read) == NULL)
            *write++ = *read;
    }
    *write = '\0';
    return s;
}

char *str_collapse_spaces(char *s)
{
    if (s == NULL)
        return NULL;

    char *write = s;
    bool in_space = false;
    for (const char *read = s; *read != '\0'; read++) {
        if (isspace(UCH(*read))) {
            if (!in_space)
                *write++ = ' ';
            in_space = true;
        } else {
            *write++ = *read;
            in_space = false;
        }
    }
    *write = '\0';
    return s;
}

/* ------------------------------------------------------------------ */
/* Dönüştürme                                                          */
/* ------------------------------------------------------------------ */

char *str_replace(const char *s, const char *from, const char *to)
{
    if (s == NULL || from == NULL || to == NULL)
        return NULL;
    if (*from == '\0')
        return str_dup(s);

    size_t from_len = strlen(from);
    size_t to_len = strlen(to);
    size_t hits = str_count(s, from);
    size_t result_len = strlen(s) - hits * from_len + hits * to_len;

    char *result = malloc(result_len + 1);
    if (result == NULL)
        return NULL;

    char *out = result;
    const char *cursor = s;
    for (const char *hit = strstr(cursor, from); hit != NULL; hit = strstr(cursor, from)) {
        size_t chunk = (size_t)(hit - cursor);
        memcpy(out, cursor, chunk);
        out += chunk;
        memcpy(out, to, to_len);
        out += to_len;
        cursor = hit + from_len;
    }
    strcpy(out, cursor);
    return result;
}

char **str_split(const char *s, const char *delim, size_t *count)
{
    if (count != NULL)
        *count = 0;
    if (s == NULL || delim == NULL || *delim == '\0')
        return NULL;

    size_t parts_len = str_count(s, delim) + 1;
    char **parts = calloc(parts_len + 1, sizeof *parts);
    if (parts == NULL)
        return NULL;

    size_t delim_len = strlen(delim);
    const char *cursor = s;
    for (size_t i = 0; i < parts_len; i++) {
        const char *hit = strstr(cursor, delim);
        size_t chunk = hit ? (size_t)(hit - cursor) : strlen(cursor);

        parts[i] = str_ndup(cursor, chunk);
        if (parts[i] == NULL) {
            str_split_free(parts);
            return NULL;
        }
        cursor += chunk + (hit ? delim_len : 0);
    }

    if (count != NULL)
        *count = parts_len;
    return parts;
}

void str_split_free(char **parts)
{
    if (parts == NULL)
        return;
    for (char **p = parts; *p != NULL; p++)
        free(*p);
    free(parts);
}

char *str_join(const char *const *parts, size_t count, const char *sep)
{
    if (parts == NULL && count > 0)
        return NULL;
    if (sep == NULL)
        sep = "";

    size_t sep_len = strlen(sep);
    size_t total = 0;
    for (size_t i = 0; i < count; i++)
        total += strlen(parts[i] ? parts[i] : "");
    if (count > 1)
        total += sep_len * (count - 1);

    char *result = malloc(total + 1);
    if (result == NULL)
        return NULL;

    char *out = result;
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            memcpy(out, sep, sep_len);
            out += sep_len;
        }
        const char *part = parts[i] ? parts[i] : "";
        size_t part_len = strlen(part);
        memcpy(out, part, part_len);
        out += part_len;
    }
    *out = '\0';
    return result;
}

char *str_to_upper(char *s)
{
    if (s == NULL)
        return NULL;
    for (char *p = s; *p != '\0'; p++)
        *p = (char)toupper(UCH(*p));
    return s;
}

char *str_to_lower(char *s)
{
    if (s == NULL)
        return NULL;
    for (char *p = s; *p != '\0'; p++)
        *p = (char)tolower(UCH(*p));
    return s;
}

char *str_reverse(char *s)
{
    if (s == NULL)
        return NULL;

    size_t len = strlen(s);
    for (size_t i = 0, j = len; i + 1 < j; i++, j--) {
        char tmp = s[i];
        s[i] = s[j - 1];
        s[j - 1] = tmp;
    }
    return s;
}

char *str_repeat(const char *s, size_t times)
{
    if (s == NULL)
        return NULL;

    size_t len = strlen(s);
    if (len > 0 && times > (SIZE_MAX - 1) / len)
        return NULL;

    char *result = malloc(len * times + 1);
    if (result == NULL)
        return NULL;

    for (size_t i = 0; i < times; i++)
        memcpy(result + i * len, s, len);
    result[len * times] = '\0';
    return result;
}

/* Üç doldurma fonksiyonunun ortak işçisi. `left`, metnin önüne kaç dolgu
 * karakteri geleceğidir; geri kalanı metnin arkasına gelir. */
static char *pad_with(const char *s, size_t width, char pad, size_t left)
{
    size_t len = strlen(s);
    size_t total = len < width ? width : len;
    size_t right = total - len - left;

    char *result = malloc(total + 1);
    if (result == NULL)
        return NULL;

    memset(result, pad, left);
    memcpy(result + left, s, len);
    memset(result + left + len, pad, right);
    result[total] = '\0';
    return result;
}

char *str_pad_left(const char *s, size_t width, char pad)
{
    if (s == NULL)
        return NULL;
    size_t len = strlen(s);
    return pad_with(s, width, pad, len < width ? width - len : 0);
}

char *str_pad_right(const char *s, size_t width, char pad)
{
    if (s == NULL)
        return NULL;
    return pad_with(s, width, pad, 0);
}

char *str_center(const char *s, size_t width, char pad)
{
    if (s == NULL)
        return NULL;
    size_t len = strlen(s);
    return pad_with(s, width, pad, len < width ? (width - len) / 2 : 0);
}

/* Türkçe harflerin iki baytlık UTF-8 dizilerini ASCII'ye eşler.
 * Çift bunlardan biri değilse 0 döner. */
static char fold_turkish(unsigned char lead, unsigned char next)
{
    if (lead == 0xC3) {
        switch (next) {
        case 0x87: case 0xA7: return 'c'; /* Ç ç */
        case 0x96: case 0xB6: return 'o'; /* Ö ö */
        case 0x9C: case 0xBC: return 'u'; /* Ü ü */
        }
    } else if (lead == 0xC4) {
        switch (next) {
        case 0x9E: case 0x9F: return 'g'; /* Ğ ğ */
        case 0xB0: case 0xB1: return 'i'; /* İ ı */
        }
    } else if (lead == 0xC5) {
        switch (next) {
        case 0x9E: case 0x9F: return 's'; /* Ş ş */
        }
    }
    return 0;
}

char *str_slugify(const char *s)
{
    if (s == NULL)
        return NULL;

    /* Bir slug hiçbir zaman kaynağından uzun olmaz. */
    char *slug = malloc(strlen(s) + 1);
    if (slug == NULL)
        return NULL;

    size_t out = 0;
    bool pending_dash = false;
    for (const unsigned char *p = (const unsigned char *)s; *p != '\0'; p++) {
        char c = 0;
        if (isalnum(*p)) {
            c = (char)tolower(*p);
        } else if (*p >= 0xC0 && p[1] != '\0') {
            c = fold_turkish(p[0], p[1]);
            if (c != 0)
                p++;
        }

        if (c == 0) {
            pending_dash = out > 0;
            continue;
        }
        if (pending_dash) {
            slug[out++] = '-';
            pending_dash = false;
        }
        slug[out++] = c;
    }
    slug[out] = '\0';
    return slug;
}

/* ------------------------------------------------------------------ */
/* Güvenli bellek yardımcıları                                         */
/* ------------------------------------------------------------------ */

/* strnlen() C99 değil POSIX'tir, bu yüzden yerel bir kopyasını tutuyoruz. */
static size_t bounded_len(const char *s, size_t max)
{
    size_t len = 0;
    while (len < max && s[len] != '\0')
        len++;
    return len;
}

size_t str_safe_copy(char *dst, const char *src, size_t size)
{
    size_t src_len = strlen(src);
    if (size > 0) {
        size_t n = src_len < size - 1 ? src_len : size - 1;
        memcpy(dst, src, n);
        dst[n] = '\0';
    }
    return src_len;
}

size_t str_safe_cat(char *dst, const char *src, size_t size)
{
    size_t dst_len = bounded_len(dst, size);
    if (dst_len == size)
        return size + strlen(src);
    return dst_len + str_safe_copy(dst + dst_len, src, size - dst_len);
}

char *str_dup(const char *s)
{
    if (s == NULL)
        return NULL;
    return str_ndup(s, strlen(s));
}

char *str_ndup(const char *s, size_t n)
{
    if (s == NULL)
        return NULL;

    size_t len = bounded_len(s, n);
    char *copy = malloc(len + 1);
    if (copy == NULL)
        return NULL;
    memcpy(copy, s, len);
    copy[len] = '\0';
    return copy;
}

/* ------------------------------------------------------------------ */
/* Kontroller ve sayılar                                               */
/* ------------------------------------------------------------------ */

bool str_is_numeric(const char *s)
{
    if (s == NULL)
        return false;
    if (*s == '+' || *s == '-')
        s++;
    if (*s == '\0')
        return false;
    for (; *s != '\0'; s++) {
        if (!isdigit(UCH(*s)))
            return false;
    }
    return true;
}

bool str_is_alpha(const char *s)
{
    if (s == NULL || *s == '\0')
        return false;
    for (; *s != '\0'; s++) {
        if (!isalpha(UCH(*s)))
            return false;
    }
    return true;
}

bool str_equals_ignore_case(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
        return a == b;
    for (; *a != '\0' && *b != '\0'; a++, b++) {
        if (tolower(UCH(*a)) != tolower(UCH(*b)))
            return false;
    }
    return *a == *b;
}

bool str_to_long(const char *s, long *out)
{
    if (s == NULL || out == NULL || str_is_blank(s))
        return false;

    char *end = NULL;
    errno = 0;
    long value = strtol(s, &end, 10);
    if (errno == ERANGE || *end != '\0')
        return false;

    *out = value;
    return true;
}

bool str_to_int(const char *s, int *out)
{
    long value;
    if (out == NULL || !str_to_long(s, &value))
        return false;
    if (value < INT_MIN || value > INT_MAX)
        return false;

    *out = (int)value;
    return true;
}

bool str_to_double(const char *s, double *out)
{
    if (s == NULL || out == NULL || str_is_blank(s))
        return false;

    char *end = NULL;
    errno = 0;
    double value = strtod(s, &end);
    if (errno == ERANGE || *end != '\0')
        return false;

    *out = value;
    return true;
}

char *str_from_int(long value)
{
    /* 64 bit long, işaret ve sonlandırıcı için yeterli. */
    char buffer[24];
    snprintf(buffer, sizeof buffer, "%ld", value);
    return str_dup(buffer);
}

size_t str_utf8_len(const char *s)
{
    if (s == NULL)
        return 0;

    size_t count = 0;
    for (; *s != '\0'; s++) {
        /* Devam baytları 10xxxxxx biçimindedir; onları atla. */
        if ((UCH(*s) & 0xC0) != 0x80)
            count++;
    }
    return count;
}

/* ------------------------------------------------------------------ */
/* Algoritmalar                                                        */
/* ------------------------------------------------------------------ */

char *str_hex_encode(const unsigned char *data, size_t len)
{
    static const char digits[] = "0123456789abcdef";

    if (data == NULL && len > 0)
        return NULL;

    char *hex = malloc(len * 2 + 1);
    if (hex == NULL)
        return NULL;

    for (size_t i = 0; i < len; i++) {
        hex[i * 2] = digits[data[i] >> 4];
        hex[i * 2 + 1] = digits[data[i] & 0x0F];
    }
    hex[len * 2] = '\0';
    return hex;
}

static int hex_value(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

unsigned char *str_hex_decode(const char *hex, size_t *out_len)
{
    if (hex == NULL)
        return NULL;

    size_t hex_len = strlen(hex);
    if (hex_len % 2 != 0)
        return NULL;

    /* +1, boş girdide bile geçerli bir işaretçi dönsün diye. */
    unsigned char *bytes = malloc(hex_len / 2 + 1);
    if (bytes == NULL)
        return NULL;

    for (size_t i = 0; i < hex_len / 2; i++) {
        int high = hex_value(hex[i * 2]);
        int low = hex_value(hex[i * 2 + 1]);
        if (high < 0 || low < 0) {
            free(bytes);
            return NULL;
        }
        bytes[i] = (unsigned char)(high << 4 | low);
    }

    if (out_len != NULL)
        *out_len = hex_len / 2;
    return bytes;
}

size_t str_levenshtein(const char *a, const char *b)
{
    if (a == NULL)
        a = "";
    if (b == NULL)
        b = "";

    size_t a_len = strlen(a);
    size_t b_len = strlen(b);

    /* İki satır yeterli: bir önceki ve şu an kurulan. */
    size_t *prev = malloc((b_len + 1) * sizeof *prev);
    size_t *curr = malloc((b_len + 1) * sizeof *curr);
    if (prev == NULL || curr == NULL) {
        free(prev);
        free(curr);
        return (size_t)-1;
    }

    for (size_t j = 0; j <= b_len; j++)
        prev[j] = j;

    for (size_t i = 1; i <= a_len; i++) {
        curr[0] = i;
        for (size_t j = 1; j <= b_len; j++) {
            size_t cost = a[i - 1] == b[j - 1] ? 0 : 1;
            size_t deletion = prev[j] + 1;
            size_t insertion = curr[j - 1] + 1;
            size_t substitution = prev[j - 1] + cost;

            size_t best = deletion < insertion ? deletion : insertion;
            curr[j] = best < substitution ? best : substitution;
        }
        size_t *tmp = prev;
        prev = curr;
        curr = tmp;
    }

    size_t distance = prev[b_len];
    free(prev);
    free(curr);
    return distance;
}

bool str_wildcard_match(const char *pattern, const char *s)
{
    if (pattern == NULL || s == NULL)
        return false;

    /* Son '*' için tek bir geri dönüş noktası olan yinelemeli eşleyici. */
    const char *star = NULL;
    const char *resume = NULL;

    while (*s != '\0') {
        if (*pattern == '?' || *pattern == *s) {
            pattern++;
            s++;
        } else if (*pattern == '*') {
            star = pattern++;
            resume = s;
        } else if (star != NULL) {
            pattern = star + 1;
            s = ++resume;
        } else {
            return false;
        }
    }

    while (*pattern == '*')
        pattern++;
    return *pattern == '\0';
}
