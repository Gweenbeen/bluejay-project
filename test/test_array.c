// test_array.c

#include "test.h"
#include "array.h"
#include <stddef.h>
#include <string.h>

struct Array
{
	ARRAY_DEFINE_IMPL(int);
};
ARRAY_DEFINE(struct Array, array, int);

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

// Expects 'array_at' to return null when attempting to access an address beyond the capacity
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

// Expects 'array_place' to return false when when attempting to access an address beyond the capacity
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

	ASSERT(array_reserve(&self, 64));
	ASSERT(self.capacity == 64);

	ASSERT(array_reserve(&self, 32));
	ASSERT(self.capacity == 64);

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

// Expects 'array_push_back_ptr' 
TEST(array_push_back_ptr)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	int variable = 100;

	ASSERT(array_push_back_ptr(&self, &variable) != nullptr);

	ASSERT(self.ptr[0] == variable);

	array_free(&self);
}

// Expects 'array_push_back' to double it's capacity
TEST(array_push_back_ptr_trigger_regrow)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	int variable = 100;

	ASSERT(array_push_back_ptr(&self, &variable) != nullptr);
	ASSERT(array_push_back_ptr(&self, &variable) != nullptr);
	ASSERT(array_push_back_ptr(&self, &variable) != nullptr);
	ASSERT(array_push_back_ptr(&self, &variable) != nullptr);
	ASSERT(array_push_back_ptr(&self, &variable) != nullptr);

	ASSERT(self.capacity == 8);

	array_free(&self);
}

// Expects 'array_push_back' to push a literal
TEST(array_push_back)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	int *result = array_push_back(&self, 100);

	ASSERT(result != nullptr);
	ASSERT(result == &(self.ptr[0]));
	ASSERT(self.ptr[0] == 100);
	ASSERT(self.length == 1);
	ASSERT(self.capacity == 4);

	array_free(&self);
}

// Expects 'array_push_back' to push specified number of entries
TEST(array_push_back_stress)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	constexpr size_t count = 1000000;

	for (size_t i = 0; i <= count; ++i) {
		ASSERT(array_push_back(&self, (int)i) != nullptr);
		ASSERT(self.length == i + 1);
		ASSERT(self.length <= self.capacity);
	}

	for (size_t i = 0; i < count; ++i) {
		ASSERT(self.ptr[i] == (int)i);
	}

	ASSERT(array_at(&self, count) != nullptr && *array_at(&self, count) == count);

	array_free(&self);
}

// Expects 'array_push_back' to push a literal
TEST(array_pop_back)
{
	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	ASSERT(array_push_back(&self, 100) != nullptr);

	int *n = array_at(&self, 1);
	ASSERT(n != nullptr);

	ASSERT(array_pop_back(&self) == n);
	ASSERT(array_pop_back(&self) == nullptr);
	ASSERT(array_pop_back(&self) == nullptr);

	array_free(&self);
}

// Expects 'FOR_EACH' to print every entry inserted
TEST(array_append)
{

	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	int array[64] = {0};
	array[0] = 1;
	array[63] = 64;

	ASSERT(array_append(&self, array, 64));

	ASSERT(array_at(&self, 0) != nullptr && *array_at(&self, 0) == 1);
	ASSERT(array_at(&self, 63) != nullptr && *array_at(&self, 63) == 64);
                 
	array_free(&self);
}

// Expects 'FOR_EACH' to print every entry inserted
TEST(array_for_each)
{

	struct Array self = {0};

	ASSERT(array_init(&self, 4));

	ASSERT(array_push_back(&self, 1) != nullptr);
	ASSERT(array_push_back(&self, 2) != nullptr);
	ASSERT(array_push_back(&self, 3) != nullptr);

	FOR_EACH(int *, i, self) {
		*i += 3;
	}

	for(size_t i = 0; i < self.length; ++i) {
		ASSERT(self.ptr[i] == (i + 4));
	}
                 
	array_free(&self);
}

struct CharArray
{
	ARRAY_DEFINE_IMPL(char);
};
ARRAY_DEFINE(struct CharArray, char_array, char);

TEST(array_char_array_growth)
{
    struct CharArray self = {0};
    ASSERT(char_array_init(&self, 4));

    const char values[] = "Hello world";

    for (size_t i = 0; i < sizeof(values); ++i) {
        ASSERT(char_array_push_back(&self, values[i]) != nullptr);
    }

    ASSERT(self.length == sizeof(values));
    ASSERT(memcmp(self.ptr, values, sizeof(values)) == 0);

    char_array_free(&self);
}

struct Object
{
    int id;
    double value;
    char name[64];
};

struct ObjectArray
{
	ARRAY_DEFINE_IMPL(struct Object);
};
ARRAY_DEFINE(struct ObjectArray, object_array, struct Object);

TEST(array_object_array_growth)
{
    struct ObjectArray self = {0};
    ASSERT(object_array_init(&self, 4));

    for (int i = 0; i < 100; ++i) {
        struct Object obj = {
            .id = i,
            .value = i * 0.5,
            .name = "Example",
        };

        ASSERT(object_array_push_back(&self, obj) != nullptr);
    }

    ASSERT(self.length == 100);

    for (int i = 0; i < 100; ++i) {
        struct Object *obj = object_array_at(&self, i);

        ASSERT(obj != nullptr);
        ASSERT(obj->id == i);
        ASSERT(obj->value == i * 0.5);
        ASSERT(strcmp(obj->name, "Example") == 0);
    }

    object_array_free(&self);
}

// struct SomeObject
// {
// 	char string[64];
// 	long long number;
// };

// struct SomeObjectArray
// {
// 	ARRAY_DEFINE_IMPL(struct SomeObject);
// };
// ARRAY_DEFINE(struct SomeObjectArray, some_object_array, struct SomeObject);

// TEST(array_generate)
// {
// 	struct SomeObjectArray self = {0};

// 	ASSERT(some_object_array_init(&self, 4));

// 	ASSERT(self.length == 0);
// 	ASSERT(self.capacity == 4);

// 	some_object_array_free(&self);
// }