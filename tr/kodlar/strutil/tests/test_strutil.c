#include "strutil.h"
#include "test.h"

#include <stdlib.h>

/* ---- boşluklar ve arama ------------------------------------------ */

TEST(test_trim)
{
    char a[] = "  hello \t\n";
    char b[] = "   ";
    char c[] = "x";
    CHECK_STR(str_trim(a), "hello");
    CHECK_STR(str_trim(b), "");
    CHECK_STR(str_trim(c), "x");
    CHECK(str_trim(NULL) == NULL);
}

TEST(test_ltrim_rtrim)
{
    char a[] = "  left  ";
    char b[] = "  right  ";
    CHECK_STR(str_ltrim(a), "left  ");
    CHECK_STR(str_rtrim(b), "  right");
}

TEST(test_starts_ends_with)
{
    CHECK(str_starts_with("filename.txt", "file"));
    CHECK(!str_starts_with("file", "filename"));
    CHECK(str_starts_with("abc", ""));
    CHECK(str_ends_with("filename.txt", ".txt"));
    CHECK(!str_ends_with("txt", ".txt"));
    CHECK(!str_ends_with(NULL, "a"));
}

TEST(test_index_of)
{
    CHECK(str_contains("hello world", "o w"));
    CHECK(!str_contains("hello", "xyz"));
    CHECK(str_index_of("abcabc", "bc") == 1);
    CHECK(str_index_of("abc", "z") == -1);
    CHECK(str_last_index_of("abcabc", "bc") == 4);
    CHECK(str_last_index_of("abc", "abcd") == -1);
    CHECK(str_last_index_of("aaa", "a") == 2);
}

TEST(test_count)
{
    CHECK(str_count("a,b,,c", ",") == 3);
    CHECK(str_count("aaaa", "aa") == 2);
    CHECK(str_count("abc", "") == 0);
}

TEST(test_is_blank)
{
    CHECK(str_is_blank(NULL));
    CHECK(str_is_blank(""));
    CHECK(str_is_blank(" \t\n"));
    CHECK(!str_is_blank(" a "));
}

TEST(test_strip_and_collapse)
{
    char a[] = "(555) 123-45-67";
    char b[] = "  too    many \t spaces ";
    CHECK_STR(str_strip_chars(a, "()- "), "5551234567");
    CHECK_STR(str_collapse_spaces(b), " too many spaces ");
}

/* ---- dönüştürme -------------------------------------------------- */

TEST(test_replace)
{
    char *r = str_replace("one two one", "one", "1");
    CHECK_STR(r, "1 two 1");
    free(r);

    r = str_replace("aaa", "a", "bb");
    CHECK_STR(r, "bbbbbb");
    free(r);

    r = str_replace("nothing here", "zzz", "y");
    CHECK_STR(r, "nothing here");
    free(r);
}

TEST(test_split_join)
{
    size_t count = 0;
    char **parts = str_split("a,b,,c", ",", &count);
    CHECK(count == 4);
    CHECK_STR(parts[0], "a");
    CHECK_STR(parts[2], "");
    CHECK_STR(parts[3], "c");
    CHECK(parts[4] == NULL);

    char *joined = str_join((const char *const *)parts, count, " | ");
    CHECK_STR(joined, "a | b |  | c");
    free(joined);
    str_split_free(parts);

    parts = str_split("single", ",", &count);
    CHECK(count == 1);
    CHECK_STR(parts[0], "single");
    str_split_free(parts);
}

TEST(test_case_and_reverse)
{
    char a[] = "MiXeD 123";
    char b[] = "MiXeD 123";
    char c[] = "abcd";
    char d[] = "abc";
    CHECK_STR(str_to_upper(a), "MIXED 123");
    CHECK_STR(str_to_lower(b), "mixed 123");
    CHECK_STR(str_reverse(c), "dcba");
    CHECK_STR(str_reverse(d), "cba");
}

TEST(test_repeat)
{
    char *r = str_repeat("ab", 3);
    CHECK_STR(r, "ababab");
    free(r);

    r = str_repeat("ab", 0);
    CHECK_STR(r, "");
    free(r);
}

TEST(test_padding)
{
    char *r = str_pad_left("42", 5, '0');
    CHECK_STR(r, "00042");
    free(r);

    r = str_pad_right("ab", 4, '.');
    CHECK_STR(r, "ab..");
    free(r);

    r = str_center("hi", 7, '*');
    CHECK_STR(r, "**hi***");
    free(r);

    r = str_pad_left("toolong", 3, ' ');
    CHECK_STR(r, "toolong");
    free(r);
}

TEST(test_slugify)
{
    char *r = str_slugify("Merhaba Dünya!");
    CHECK_STR(r, "merhaba-dunya");
    free(r);

    r = str_slugify("  Çok   Güzel Şeyler, İyi Işık  ");
    CHECK_STR(r, "cok-guzel-seyler-iyi-isik");
    free(r);

    r = str_slugify("C99 & POSIX");
    CHECK_STR(r, "c99-posix");
    free(r);
}

/* ---- güvenli bellek yardımcıları --------------------------------- */

TEST(test_safe_copy_cat)
{
    char buf[8];
    CHECK(str_safe_copy(buf, "hello", sizeof buf) == 5);
    CHECK_STR(buf, "hello");

    CHECK(str_safe_copy(buf, "much too long", sizeof buf) == 13);
    CHECK_STR(buf, "much to");

    str_safe_copy(buf, "ab", sizeof buf);
    CHECK(str_safe_cat(buf, "cd", sizeof buf) == 4);
    CHECK_STR(buf, "abcd");
    CHECK(str_safe_cat(buf, "efghij", sizeof buf) == 10);
    CHECK_STR(buf, "abcdefg");
}

TEST(test_dup)
{
    char *a = str_dup("copy");
    char *b = str_ndup("truncate", 5);
    char *c = str_ndup("ab", 10);
    CHECK_STR(a, "copy");
    CHECK_STR(b, "trunc");
    CHECK_STR(c, "ab");
    free(a);
    free(b);
    free(c);
}

/* ---- kontroller ve sayılar --------------------------------------- */

TEST(test_predicates)
{
    CHECK(str_is_numeric("12345"));
    CHECK(str_is_numeric("-7"));
    CHECK(!str_is_numeric("-"));
    CHECK(!str_is_numeric("12a"));
    CHECK(str_is_alpha("abcXYZ"));
    CHECK(!str_is_alpha("abc1"));
    CHECK(!str_is_alpha(""));
    CHECK(str_equals_ignore_case("HeLLo", "hello"));
    CHECK(!str_equals_ignore_case("hello", "hell"));
}

TEST(test_number_parsing)
{
    int i = 0;
    long l = 0;
    double d = 0.0;

    CHECK(str_to_int("123", &i) && i == 123);
    CHECK(str_to_int("-45", &i) && i == -45);
    CHECK(!str_to_int("12x", &i));
    CHECK(!str_to_int("", &i));
    CHECK(!str_to_int("99999999999999999999", &i));
    CHECK(str_to_long("9000000", &l) && l == 9000000L);
    CHECK(str_to_double("3.5", &d) && d == 3.5);
    CHECK(!str_to_double("3.5.1", &d));

    char *s = str_from_int(-2026);
    CHECK_STR(s, "-2026");
    free(s);
}

TEST(test_utf8_len)
{
    CHECK(str_utf8_len("abc") == 3);
    CHECK(str_utf8_len("çğış") == 4);
    CHECK(str_utf8_len("") == 0);
}

/* ---- algoritmalar ------------------------------------------------ */

TEST(test_hex_roundtrip)
{
    const unsigned char data[] = { 0x00, 0x7f, 0xab, 0xff };
    char *hex = str_hex_encode(data, sizeof data);
    CHECK_STR(hex, "007fabff");

    size_t len = 0;
    unsigned char *back = str_hex_decode(hex, &len);
    CHECK(len == sizeof data);
    CHECK(back != NULL && memcmp(back, data, len) == 0);
    free(hex);
    free(back);

    CHECK(str_hex_decode("abc", &len) == NULL);
    CHECK(str_hex_decode("zz", &len) == NULL);
}

TEST(test_levenshtein)
{
    CHECK(str_levenshtein("kitten", "sitting") == 3);
    CHECK(str_levenshtein("", "abc") == 3);
    CHECK(str_levenshtein("same", "same") == 0);
}

TEST(test_wildcard)
{
    CHECK(str_wildcard_match("*.txt", "notes.txt"));
    CHECK(!str_wildcard_match("*.txt", "notes.md"));
    CHECK(str_wildcard_match("file-??.log", "file-07.log"));
    CHECK(str_wildcard_match("a*b*c", "aXXbYYc"));
    CHECK(!str_wildcard_match("a*b*c", "aXXbYY"));
    CHECK(str_wildcard_match("*", ""));
}

int main(void)
{
    RUN(test_trim);
    RUN(test_ltrim_rtrim);
    RUN(test_starts_ends_with);
    RUN(test_index_of);
    RUN(test_count);
    RUN(test_is_blank);
    RUN(test_strip_and_collapse);
    RUN(test_replace);
    RUN(test_split_join);
    RUN(test_case_and_reverse);
    RUN(test_repeat);
    RUN(test_padding);
    RUN(test_slugify);
    RUN(test_safe_copy_cat);
    RUN(test_dup);
    RUN(test_predicates);
    RUN(test_number_parsing);
    RUN(test_utf8_len);
    RUN(test_hex_roundtrip);
    RUN(test_levenshtein);
    RUN(test_wildcard);
    return TEST_REPORT();
}
