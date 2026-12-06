/*
 * test.h - a deliberately tiny test harness.
 *
 * Each TEST() is a plain function; RUN() calls it and prints the result.
 * CHECK() records a failure but keeps going so one run shows every
 * broken assertion, not just the first.
 */
#ifndef TEST_H
#define TEST_H

#include <stdio.h>
#include <string.h>

static int test_failures = 0;
static int test_checks = 0;

#define TEST(name) static void name(void)

#define CHECK(cond)                                                       \
    do {                                                                  \
        test_checks++;                                                    \
        if (!(cond)) {                                                    \
            test_failures++;                                              \
            fprintf(stderr, "  %s:%d: CHECK(%s) failed\n",                \
                    __FILE__, __LINE__, #cond);                           \
        }                                                                 \
    } while (0)

#define CHECK_STR(actual, expected)                                       \
    do {                                                                  \
        const char *a_ = (actual);                                        \
        const char *e_ = (expected);                                      \
        test_checks++;                                                    \
        if (a_ == NULL || strcmp(a_, e_) != 0) {                          \
            test_failures++;                                              \
            fprintf(stderr, "  %s:%d: expected \"%s\", got \"%s\"\n",     \
                    __FILE__, __LINE__, e_, a_ ? a_ : "(null)");          \
        }                                                                 \
    } while (0)

#define RUN(name)                                                         \
    do {                                                                  \
        int before_ = test_failures;                                      \
        name();                                                           \
        printf("%-40s %s\n", #name,                                       \
               test_failures == before_ ? "ok" : "FAILED");               \
    } while (0)

#define TEST_REPORT()                                                     \
    (printf("\n%d checks, %d failed\n", test_checks, test_failures),      \
     test_failures == 0 ? 0 : 1)

#endif /* TEST_H */
