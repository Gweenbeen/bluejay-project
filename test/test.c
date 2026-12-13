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
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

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
	size_t expected_capacity = 4;

	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	ASSERT(self.capacity == expected_capacity);

	array_free(&self);
}

// Expects 'array_init' to, when given an 'initial_capacity' of 0, initialize 'capacity' with 'ARRAY_DEFAULT_CAPACITY' 
TEST(array_init_default_capacity)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	ASSERT(self.capacity == ARRAY_DEFAULT_CAPACITY);

	array_free(&self);
}

// Expects 'array_init' to return the address of the pointer
TEST(array_at)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	ASSERT(array_at(&self, 0) == &(self.ptr[0]));

	array_free(&self);
}

// Expects 'array_at' to return null
TEST(array_at_out_of_bounds)
{
	struct Array self = {0};
	ASSERT(array_init(&self, 4));

	ASSERT(array_at(&self, 4) == nullptr);
	ASSERT(array_at(&self, 5) == nullptr);
	ASSERT(array_at(&self, 16) == nullptr);

	array_free(&self);
}

// Expects 'array_place' to place the value of 'variable' at the address of 'ptr[0]'
TEST(array_place)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	int variable = 100;

	ASSERT(array_place(&self, 0, &variable));

	ASSERT(self.ptr[0] == variable);

	array_free(&self);
}

// Expects 'array_place' to return false
TEST(array_place_out_of_bounds)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	int variable = 100;

	ASSERT(!array_place(&self, 4, &variable));
	ASSERT(!array_place(&self, 5, &variable));
	ASSERT(!array_place(&self, 16, &variable));

	array_free(&self);
}

// Expects 'array_reserve' to update 'capacity'
TEST(array_reserve)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	ASSERT(array_reserve(&self, 8));

	ASSERT(self.capacity == 8);
	ASSERT(self.capacity != 10);

	array_free(&self);
}

// Expects 'array_reserve' to return true
TEST(array_reserve_less_entries)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 16));

	ASSERT(array_reserve(&self, 15));

	ASSERT(self.capacity == 16);

	array_free(&self);
}

// Expects 'array_place' to return false
TEST(array_push_back)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	int variable = 100;

	ASSERT(array_push_back(&self, &variable) != nullptr);

	ASSERT(self.ptr[0] == variable);

	array_free(&self);
}

// Expects 'array_place' to return false
TEST(array_push_back_trigger_regrow)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	int variable = 100;

	ASSERT(array_push_back(&self, &variable) != nullptr);
	ASSERT(array_push_back(&self, &variable) != nullptr);
	ASSERT(array_push_back(&self, &variable) != nullptr);
	ASSERT(array_push_back(&self, &variable) != nullptr);
	ASSERT(array_push_back(&self, &variable) != nullptr);

	ASSERT(self.capacity == 8);

	array_free(&self);
}

// Expects 'array_place' to return false
TEST(array_push_back_obj_stress)
{
	size_t stress_size = 1000000;

	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	for (size_t i = 0; i <= stress_size; ++i) {
		ASSERT(array_push_back_obj(&self, (int)i) != nullptr);
	}

	ASSERT(*array_at(&self, stress_size) == stress_size);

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
	RUN_TEST(array_at_out_of_bounds);
	RUN_TEST(array_place);
	RUN_TEST(array_place_out_of_bounds);
	RUN_TEST(array_reserve);
	RUN_TEST(array_reserve_less_entries);
	RUN_TEST(array_push_back);
	RUN_TEST(array_push_back_trigger_regrow);
	RUN_TEST(array_push_back_obj_stress);

	return 0;
}