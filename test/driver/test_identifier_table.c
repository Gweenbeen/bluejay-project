// Copyright (c) 2026 Justin Wallace
// test_identifier_table.c

#include "test.h"
#include "driver/identifier_table.h"
#include <string.h>

TEST(test_identifier_table)
{
	struct StringBuffer self = {0};

	ASSERT(string_buffer_init(&self));

	ASSERT(string_buffer_append(&self, "aah", 3));

	ASSERT(string_buffer_append(&self, "bbb", 3));

	ASSERT(string_buffer_append(&self, "ccc", 3));

	ASSERT(string_buffer_append(&self, "ddd", 3));

	ASSERT(string_buffer_append(&self, "eee", 3));

	ASSERT(string_buffer_append(&self, "fff", 3));

	ASSERT(string_buffer_append(&self, "ggg", 3));

	ASSERT(strcmp(self.ptr, "aah") == 0);
	ASSERT(strcmp(self.ptr + 4, "bbb") == 0);
	ASSERT(strcmp(self.ptr + 8, "ccc") == 0);
	ASSERT(strcmp(self.ptr + 12, "ddd") == 0);
	ASSERT(strcmp(self.ptr + 16, "eee") == 0);
	ASSERT(strcmp(self.ptr + 20, "fff") == 0);
	ASSERT(strcmp(self.ptr + 24, "ggg") == 0);

	string_buffer_free(&self);
}

TEST(test_identifier_table_again)
{
	struct IdentifierTable self = {0};

	ASSERT(identifier_table_init(&self));

	identifier_table_intern(&self, "something", 8);
	identifier_table_intern(&self, "something", 8);
	identifier_table_intern(&self, "something", 8);
	identifier_table_intern(&self, "something", 8);
	identifier_table_intern(&self, "something", 8);

	printf("%u\n", self.items[2].offset);


	identifier_table_free(&self);
}