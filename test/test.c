// test.c - Testing entry point

#include "test.h"
#include "support/tmemory.h"
#include <stdio.h>
#include <stdarg.h>

TEST(smoke)
{
	ASSERT(1 == 1);
	ASSERT(1 == 1);
	ASSERT(1 == 1);
}

static struct TestCase *head = nullptr;
static struct TestCase *tail = nullptr;

void test_register(struct TestCase *test)
{
    if (tail == nullptr) {
        head = test;
    } else {
        tail->next = test;
    }

    tail = test;
}

int main(void)
{
    size_t count = 0;

    for (struct TestCase *test = head; test != nullptr; test = test->next)
    {
        test->func();

        printf("[PASS] %s\n", test->name);
        ++count;
    }

    printf("\n%zu tests passed.\n", count);

    allocator_stats_print(&ALLOCATION_STATS);

    return 0;
}