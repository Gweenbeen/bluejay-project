// Copyright (c) 2026 Justin Wallace
// test_array.c

#include "test.h"
#include "support/tmemory.h"
#include <stddef.h>

TEST(tmemory_smoke)
{
	struct AllocatorBase self = {0};
	self.handle = nullptr;
	self.base_alloc = nullptr;
	self.base_realloc = nullptr;
	self.base_free = nullptr;
}