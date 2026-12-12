// test.c - Testing entry point

#include "test.h"
#include "array.h"
#include <stdio.h>
#include <stdarg.h>

TEST(smoke)
{
	CHECK(1 == 1);
	CHECK(1 == 1);
	CHECK(1 == 1);
}

TEST(array_smoke)
{

}

int main(int argc, const char *argv[])
{
	RUN_TEST(smoke);


	return 0;
} 