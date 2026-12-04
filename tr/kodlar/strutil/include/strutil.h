/*
 * strutil.h - C99 için küçük, bağımlılıksız dizgi yardımcıları.
 *
 * Bu başlık dosyası boyunca kullanılan kurallar:
 *   - `char *` döndüren ve "bellek ayırır" diye belgelenen fonksiyonlar yeni
 *     bir heap tamponu döndürür. Sahibi çağıran taraftır, free() ile bırakmalıdır.
 *   - "yerinde" diye belgelenen fonksiyonlar aldıkları tamponu değiştirir ve
 *     kolaylık olsun diye aynı işaretçiyi döndürür.
 *   - NULL girdi her yerde kabul edilir: koşul fonksiyonları false, bellek
 *     ayıran fonksiyonlar NULL, yerinde çalışan fonksiyonlar NULL döndürür.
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
/* Boşluklar ve arama                                                  */
/* ------------------------------------------------------------------ */

/** Baştaki ve sondaki boşlukları yerinde siler. */
char *str_trim(char *s);

/** Baştaki boşlukları yerinde siler. */
char *str_ltrim(char *s);

/** Sondaki boşlukları yerinde siler. */
char *str_rtrim(char *s);

/** `s`, `prefix` ile başlıyorsa true döner. */
bool str_starts_with(const char *s, const char *prefix);

/** `s`, `suffix` ile bitiyorsa true döner. */
bool str_ends_with(const char *s, const char *suffix);

/** `needle`, `s` içinde herhangi bir yerde geçiyorsa true döner. */
bool str_contains(const char *s, const char *needle);

/** `needle` ifadesinin ilk geçtiği indeks, yoksa -1. */
long str_index_of(const char *s, const char *needle);

/** `needle` ifadesinin son geçtiği indeks, yoksa -1. */
long str_last_index_of(const char *s, const char *needle);

/** `needle` ifadesinin `s` içinde çakışmadan kaç kez geçtiği. */
size_t str_count(const char *s, const char *needle);

/** `s` NULL, boş ya da yalnızca boşluktan oluşuyorsa true. */
bool str_is_blank(const char *s);

/** `chars` içinde bulunan her karakteri `s` içinden yerinde siler. */
char *str_strip_chars(char *s, const char *chars);

/** Art arda gelen boşlukları tek bir boşluğa indirir, yerinde. */
char *str_collapse_spaces(char *s);

/* ------------------------------------------------------------------ */
/* Dönüştürme                                                          */
/* ------------------------------------------------------------------ */

/** Her `from` ifadesini `to` ile değiştirir. Bellek ayırır. */
char *str_replace(const char *s, const char *from, const char *to);

/**
 * `s` dizgisini `delim` ile böler. Sonu NULL ile biten bir dizgi dizisi
 * ayırır; parça sayısı, NULL değilse `*count` içine yazılır.
 * Sonucu str_split_free() ile serbest bırakın.
 */
char **str_split(const char *s, const char *delim, size_t *count);

/** str_split() tarafından döndürülen diziyi serbest bırakır. */
void str_split_free(char **parts);

/** `count` adet dizgiyi aralarına `sep` koyarak birleştirir. Bellek ayırır. */
char *str_join(const char *const *parts, size_t count, const char *sep);

/** ASCII büyük harfe çevirir, yerinde. */
char *str_to_upper(char *s);

/** ASCII küçük harfe çevirir, yerinde. */
char *str_to_lower(char *s);

/** `s` dizgisinin baytlarını ters çevirir, yerinde. */
char *str_reverse(char *s);

/** `s` dizgisini `times` kez tekrarlayarak döndürür. Bellek ayırır. */
char *str_repeat(const char *s, size_t times);

/** `s` dizgisinin soluna `width` karaktere kadar `pad` ekler. Bellek ayırır. */
char *str_pad_left(const char *s, size_t width, char pad);

/** `s` dizgisinin sağına `width` karaktere kadar `pad` ekler. Bellek ayırır. */
char *str_pad_right(const char *s, size_t width, char pad);

/** `s` dizgisini `pad` kullanarak `width` karakter içinde ortalar. Bellek ayırır. */
char *str_center(const char *s, size_t width, char pad);

/**
 * URL dostu bir slug üretir: küçük ASCII harfler ve rakamlar, kelimeler '-'
 * ile birleştirilir. Türkçe harfler sadeleştirilir (ş -> s, İ -> i).
 * Bellek ayırır.
 */
char *str_slugify(const char *s);

/* ------------------------------------------------------------------ */
/* Güvenli bellek yardımcıları                                         */
/* ------------------------------------------------------------------ */

/**
 * `src` dizgisini `size` kapasiteli `dst` içine kopyalar, sonuna her zaman NUL koyar.
 * strlen(src) döndürür; dönen değer >= size ise kopya kesilmiştir.
 */
size_t str_safe_copy(char *dst, const char *src, size_t size);

/**
 * `src` dizgisini `size` kapasiteli `dst` sonuna ekler, sonuna her zaman NUL koyar.
 * Kesilme olmasaydı sonucun alacağı uzunluğu döndürür.
 */
size_t str_safe_cat(char *dst, const char *src, size_t size);

/** Taşınabilir strdup(). Bellek ayırır. */
char *str_dup(const char *s);

/** `s` dizgisinin en fazla `n` baytını kopyalar. Bellek ayırır. */
char *str_ndup(const char *s, size_t n);

/* ------------------------------------------------------------------ */
/* Kontroller ve sayılar                                               */
/* ------------------------------------------------------------------ */

/** `s` isteğe bağlı işaretli bir ondalık rakam dizisiyse true. */
bool str_is_numeric(const char *s);

/** `s` boş değilse ve yalnızca ASCII harf içeriyorsa true. */
bool str_is_alpha(const char *s);

/** ASCII büyük/küçük harf duyarsız eşitlik. */
bool str_equals_ignore_case(const char *a, const char *b);

/**
 * Dizginin tamamını int olarak ayrıştırır. Boş girdi, sonda fazladan
 * karakter ya da taşma durumunda false döner; o zaman `*out` değişmez.
 */
bool str_to_int(const char *s, int *out);

/** long için str_to_int() ile aynı. */
bool str_to_long(const char *s, long *out);

/** double için str_to_int() ile aynı. */
bool str_to_double(const char *s, double *out);

/** `value` değerini ondalık olarak biçimlendirir. Bellek ayırır. */
char *str_from_int(long value);

/** `s` içindeki UTF-8 kod noktası sayısı (bayt sayısı değil). */
size_t str_utf8_len(const char *s);

/* ------------------------------------------------------------------ */
/* Algoritmalar                                                        */
/* ------------------------------------------------------------------ */

/** `len` baytın küçük harfli hex kodlaması. Bellek ayırır. */
char *str_hex_encode(const unsigned char *data, size_t len);

/**
 * Bir hex dizgisini çözer. `strlen(hex) / 2` bayt ayırır ve uzunluğu
 * `*out_len` içine yazar. Tek uzunlukta ya da geçersiz rakamda NULL döner.
 */
unsigned char *str_hex_decode(const char *hex, size_t *out_len);

/** `a` ile `b` arasındaki Levenshtein düzenleme mesafesi. */
size_t str_levenshtein(const char *a, const char *b);

/** Glob tarzı eşleme: '*' herhangi bir dizi, '?' herhangi tek bir karakter. */
bool str_wildcard_match(const char *pattern, const char *s);

#ifdef __cplusplus
}
#endif

#endif /* STRUTIL_H */
