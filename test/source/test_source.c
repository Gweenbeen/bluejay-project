// Copyright (c) 2026 Justin Wallace
// test_source.c

#include "test.h"
#include "source/source.h"

TEST(source_smoke)
{
	struct Source self = {0};

	const char string[] = "text!!!";

	ASSERT(source_load_string(&self, string, sizeof(string)));

	ASSERT(self.length == sizeof(string));

	source_free(&self);

	ASSERT(self.ptr == nullptr);
	ASSERT(self.length == 0);
}