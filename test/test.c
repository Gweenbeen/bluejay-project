// test.c - Testing entry point

#include "test.h"
#include "array.h"
#include <stdio.h>
#include <stdarg.h>

TEST(smoke)
{
	ASSERT(1 == 1);
	ASSERT(1 == 1);
	ASSERT(1 == 1);
}

// Smoke test
TEST(array_smoke)
{
	struct Array self = {0};

	ASSERT(self.ptr == nullptr);
	ASSERT(self.length == 0);
	ASSERT(self.capacity == 0);
}

// Expects Array to initialize and release
TEST(array_init_and_free)
{
	static bool init = false;

	struct Array self = {0};

	init = array_init(&self, 4);
	ASSERT(init == true);
	ASSERT(self.length == 0);
	ASSERT(self.capacity == 4);

	array_free(&self);
	ASSERT(self.ptr == nullptr);
	ASSERT(self.length == 0);
	ASSERT(self.capacity == 0);
}

// Expects 'array_init' to initialize 'capacity' with 'expected_capacity'
TEST(array_init_specified_capacity)
{
	static size_t expected_capacity = 16;
	static bool init = false;

	struct Array self = {0};

	init = array_init(&self, expected_capacity);
	ASSERT(init == true);

	ASSERT(self.capacity == expected_capacity);

	array_free(&self);
}

// Expects 'array_init' to, when given an 'initial_capacity' of 0, initialize 'capacity' with 'ARRAY_DEFAULT_CAPACITY' 
TEST(array_init_default_capacity)
{
	static bool init = false;

	struct Array self = {0};

	init = array_init(&self, 0);
	ASSERT(init == true);

	ASSERT(self.capacity == ARRAY_DEFAULT_CAPACITY);

	array_free(&self);
}

// Expects 'array_init' to return the address of the pointer
TEST(array_at)
{
	static bool init = false;

	struct Array self = {0};

	init = array_init(&self, 4);
	ASSERT(init == true);

	int *address = array_at(&self, 0);
	ASSERT(self.ptr == address);

	array_free(&self);
}

// Expects 'array_init' to return the address of the pointer
TEST(array_at_2)
{
	static bool init = false;

	struct Array self = {0};

	init = array_init(&self, 4);
	ASSERT(init == true);

	int *address = array_at(&self, 4);
	ASSERT(address != nullptr);

	array_free(&self);
}

// Expects 'array_at' to return null
TEST(array_at_out_of_bounds)
{
	static int *address = nullptr;
	static bool init = false;

	struct Array self = {0};

	init = array_init(&self, 4);
	ASSERT(init == true);

	address = array_at(&self, 16);
	ASSERT(address == nullptr);

	address = array_at(&self, -16);
	ASSERT(address == nullptr);

	array_free(&self);
}

// Expects 'array_place' to place the value of 'variable' at the address of 'ptr[0]'
TEST(array_place)
{
	static bool init = false;
	static bool place = false;

	struct Array self = {0};

	init = array_init(&self, 4);
	ASSERT(init == true);

	int variable = 32;

	place = array_place(&self, 0, &variable);
	ASSERT(place == true);
	ASSERT(self.ptr[0] == variable);

	array_free(&self);
}

// Expects 'array_place' to return false
TEST(array_place_out_of_bounds)
{
	static int *address = nullptr;
	static bool init = false;
	static bool place = false;

	struct Array self = {0};

	init = array_init(&self, 4);
	ASSERT(init == true);

	place = array_place(&self, 16, nullptr);
	ASSERT(place == false);

	place = array_place(&self, -16, nullptr);
	ASSERT(place == false);

	array_free(&self);
}


int main(int argc, const char *argv[])
{
	RUN_TEST(smoke);

	RUN_TEST(array_smoke);
	RUN_TEST(array_init_and_free);
	RUN_TEST(array_init_specified_capacity);
	RUN_TEST(array_init_default_capacity);
	RUN_TEST(array_at);
	RUN_TEST(array_at_2);
	RUN_TEST(array_at_out_of_bounds);
	RUN_TEST(array_place);
	RUN_TEST(array_place_out_of_bounds);

	return 0;
} 