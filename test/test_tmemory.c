// test_array.c

#include "test.h"
#include "tmemory.h"
#include <stddef.h>

TEST(tmemory_smoke) {
	struct AllocatorBase self = {0};
	self.handle = nullptr;
	self.b_alloc = nullptr;
	self.b_realloc = nullptr;
	self.b_free = nullptr;
}