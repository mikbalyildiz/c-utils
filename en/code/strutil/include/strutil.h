/*
 * strutil.h - small, dependency-free string helpers for C99.
 *
 * Conventions used throughout this header:
 *   - Functions that return `char *` and are documented as "allocates"
 *     return a new heap buffer. The caller owns it and must free() it.
 *   - Functions documented as "in place" modify the buffer they receive
 *     and return the same pointer for convenience.
 *   - NULL input is tolerated everywhere: predicates return false,
 *     allocating functions return NULL, in-place functions return NULL.
 *
 * Copyright (c) 2026 Muhammet Ikbal Yildiz
 * SPDX-License-Identifier: MIT
 */
#ifndef STRUTIL_H
#define STRUTIL_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Whitespace and searching                                            */
/* ------------------------------------------------------------------ */

/** Removes leading and trailing whitespace, in place. */
char *str_trim(char *s);

/** Removes leading whitespace, in place. */
char *str_ltrim(char *s);

/** Removes trailing whitespace, in place. */
char *str_rtrim(char *s);

/** Returns true if `s` begins with `prefix`. */
bool str_starts_with(const char *s, const char *prefix);

/** Returns true if `s` ends with `suffix`. */
bool str_ends_with(const char *s, const char *suffix);

/** Returns true if `needle` occurs anywhere in `s`. */
bool str_contains(const char *s, const char *needle);

/** Index of the first occurrence of `needle`, or -1. */
long str_index_of(const char *s, const char *needle);

/** Index of the last occurrence of `needle`, or -1. */
long str_last_index_of(const char *s, const char *needle);

/** Number of non-overlapping occurrences of `needle` in `s`. */
size_t str_count(const char *s, const char *needle);

/** True if `s` is NULL, empty, or contains only whitespace. */
bool str_is_blank(const char *s);

/** Removes every character found in `chars` from `s`, in place. */
char *str_strip_chars(char *s, const char *chars);

/** Collapses runs of whitespace into a single space, in place. */
char *str_collapse_spaces(char *s);

/* ------------------------------------------------------------------ */
/* Transformation                                                      */
/* ------------------------------------------------------------------ */

/** Replaces every `from` with `to`. Allocates. */
char *str_replace(const char *s, const char *from, const char *to);

/**
 * Splits `s` on `delim`. Allocates an array of strings terminated by a
 * NULL entry; the number of parts is written to `*count` when not NULL.
 * Release the result with str_split_free().
 */
char **str_split(const char *s, const char *delim, size_t *count);

/** Frees an array returned by str_split(). */
void str_split_free(char **parts);

/** Joins `count` strings with `sep` between them. Allocates. */
char *str_join(const char *const *parts, size_t count, const char *sep);

/** ASCII upper case, in place. */
char *str_to_upper(char *s);

/** ASCII lower case, in place. */
char *str_to_lower(char *s);

/** Reverses the bytes of `s`, in place. */
char *str_reverse(char *s);

/** Returns `s` repeated `times` times. Allocates. */
char *str_repeat(const char *s, size_t times);

/** Left-pads `s` with `pad` up to `width` characters. Allocates. */
char *str_pad_left(const char *s, size_t width, char pad);

/** Right-pads `s` with `pad` up to `width` characters. Allocates. */
char *str_pad_right(const char *s, size_t width, char pad);

/** Centers `s` within `width` characters using `pad`. Allocates. */
char *str_center(const char *s, size_t width, char pad);

/**
 * Builds a URL friendly slug: lower case ASCII letters and digits,
 * words joined with '-'. Turkish letters are folded (ş -> s, İ -> i).
 * Allocates.
 */
char *str_slugify(const char *s);

/* ------------------------------------------------------------------ */
/* Safe memory helpers                                                 */
/* ------------------------------------------------------------------ */

/**
 * Copies `src` into `dst` of capacity `size`, always NUL terminating.
 * Returns strlen(src); a value >= size means the copy was truncated.
 */
size_t str_safe_copy(char *dst, const char *src, size_t size);

/**
 * Appends `src` to `dst` of capacity `size`, always NUL terminating.
 * Returns the length the result would have had without truncation.
 */
size_t str_safe_cat(char *dst, const char *src, size_t size);

/** Portable strdup(). Allocates. */
char *str_dup(const char *s);

/** Duplicates at most `n` bytes of `s`. Allocates. */
char *str_ndup(const char *s, size_t n);

/* ------------------------------------------------------------------ */
/* Checks and numbers                                                  */
/* ------------------------------------------------------------------ */

/** True if `s` is an optionally signed run of decimal digits. */
bool str_is_numeric(const char *s);

/** True if `s` is non-empty and contains only ASCII letters. */
bool str_is_alpha(const char *s);

/** ASCII case-insensitive equality. */
bool str_equals_ignore_case(const char *a, const char *b);

/**
 * Parses a whole string as an int. Returns false on empty input,
 * trailing garbage or overflow; `*out` is untouched in that case.
 */
bool str_to_int(const char *s, int *out);

/** Same as str_to_int() for long. */
bool str_to_long(const char *s, long *out);

/** Same as str_to_int() for double. */
bool str_to_double(const char *s, double *out);

/** Formats `value` in decimal. Allocates. */
char *str_from_int(long value);

/** Number of UTF-8 code points in `s` (not bytes). */
size_t str_utf8_len(const char *s);

/* ------------------------------------------------------------------ */
/* Algorithms                                                          */
/* ------------------------------------------------------------------ */

/** Lower case hex encoding of `len` bytes. Allocates. */
char *str_hex_encode(const unsigned char *data, size_t len);

/**
 * Decodes a hex string. Allocates `strlen(hex) / 2` bytes and writes the
 * length to `*out_len`. Returns NULL on odd length or invalid digits.
 */
unsigned char *str_hex_decode(const char *hex, size_t *out_len);

/** Levenshtein edit distance between `a` and `b`. */
size_t str_levenshtein(const char *a, const char *b);

/** Glob style match: '*' any run, '?' any single character. */
bool str_wildcard_match(const char *pattern, const char *s);

#ifdef __cplusplus
}
#endif

#endif /* STRUTIL_H */
