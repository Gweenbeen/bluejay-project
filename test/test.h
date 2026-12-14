// testing.h - Testing facilities

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

// #define TASSERT(expr) do { if (!(expr)) fprintf(stderr, "Assertion failed\n"); ++failed; } while (0)

#pragma once

#include <stdio.h>
#include <stdlib.h>

#define ASSERT(expr) do {                              \
    if (!(expr)) {                                   \
        fprintf(stderr,                              \
            "[FAIL]\t%s:%d: %s\n",                     \
            __FILE__, __LINE__, #expr);                \
        exit(EXIT_FAILURE);                          \
    }                                                \
} while (0)

#define ASSERT_TRUE(expr) ASSERT(expr == true)
#define ASSERT_FALSE(expr) ASSERT(expr == false)
#define ASSERT_NOT_NULL(expr) ASSERT(expr != nullptr)
#define ASSERT_NULL(expr) ASSERT(expr == nullptr)

struct TestCase
{
    const char *name;
    void (*func)(void);
    struct TestCase *next;
};

void test_register(struct TestCase *test);

#define TEST(id)                                      \
    static void test_##id(void);                      \
                                                      \
    static struct TestCase test_case_##id = {         \
        .name = #id,                                  \
        .func = test_##id,                            \
        .next = nullptr,                              \
    };                                                \
                                                      \
    __attribute__((constructor))                      \
    static void register_##id(void)                   \
    {                                                 \
        test_register(&test_case_##id);               \
    }                                                 \
                                                      \
    static void test_##id(void)