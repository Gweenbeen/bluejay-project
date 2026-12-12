// testing.h - Testing facilities

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#define TASSERT(expr) do { if (!(expr)) fprintf(stderr, "Assertion failed\n"); ++failed; } while (0)

#pragma once

#include <stdio.h>
#include <stdlib.h>

#define TEST(name) void test_##name(void)

#define CHECK(expr) do {                              \
    if (!(expr)) {                                   \
        fprintf(stderr,                              \
            "[FAIL] %s:%d: %s\n",                     \
            __FILE__, __LINE__, #expr);                \
        exit(EXIT_FAILURE);                          \
    }                                                \
} while (0)

#define RUN_TEST(name) do {                          \
    printf("[ RUN ] %s\n", #name);                    \
    fflush(stdout);                                  \
    test_##name();                                   \
    printf("[PASS] %s\n", #name);                     \
} while (0)