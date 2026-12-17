// Copyright (c) 2026 Justin Wallace
// test_identifier_table.c

#include "test.h"
#include "driver/identifier_table.h"
#include "driver/token_kinds.h"
#include <string.h>
#include <time.h>

/*
TEST(identifier_table_smoke)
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
*/

TEST(identifier_info_array)
{
	struct IdentifierInfoArray self = {0};

	ASSERT(identifier_info_array_init(&self, 4));

	struct IdentifierInfo id = {
		.hash = 1,
		.offset = 0,
		.length = 0,
	};

	identifier_info_array_push_back(&self, &id);
	identifier_info_array_push_back(&self, &id);
	identifier_info_array_push_back(&self, &id);

	for (size_t i = 0; i < self.capacity; ++i) {
		if (self.ptr[i].hash == 0) {
			continue;
		}

		// printf("slot %03zu: e\n", i);
	}

	identifier_info_array_free(&self);
}

TEST(string_buffer)
{
	struct StringBuffer self = {0};

	ASSERT(string_buffer_init(&self, 2));

	uint32_t offset = 0;

	string_buffer_append(&self, "Hello!", 6, &offset);
	// printf("%s\n", self.ptr + offset);

	string_buffer_append(&self, "Wawah!", 6, &offset);
	// printf("%s\n", self.ptr + offset);

	string_buffer_append(&self, "Bfffh!", 6, &offset);
	// printf("%s\n", self.ptr + offset);

	const char big_ass_string[] = "ahsdyiuihdkjlahsdkluhasioul.dhpqodhjosiuahnbdjkas,uhdgbsahjdgiuajyshsdajdsagdjhasdksjhagdlkjasgdhksja;lhds";

	string_buffer_append(&self, big_ass_string, sizeof(big_ass_string) - 1, &offset);
	// printf("%s\n", self.ptr + offset);

	size_t index = 0;
	for (size_t i = 0; self.ptr[index] != '\0'; ++i) {
		// printf("string: %s\n", &(self.ptr[index]));

		while (self.ptr[index] != '\0') {
			++index;
		}
	}

	string_buffer_free(&self);
}

TEST(slot_map)
{
	struct SlotMap self = {0};

	ASSERT(slot_map_init(&self, 16));

	slot_map_free(&self);
}

TEST(identifier_table)
{
	struct IdentifierTable self = {0};

	ASSERT(identifier_table_init(&self));

	ASSERT(identifier_table_intern(&self, "Hello", 5) != 0);
	ASSERT(identifier_table_intern(&self, "ABCDE", 5) != 0);
	ASSERT(identifier_table_intern(&self, "Wawah", 5) != 0);
	ASSERT(identifier_table_intern(&self, "Something", 9) != 0);
	ASSERT(identifier_table_intern(&self, "Nothing", 7) != 0);
	ASSERT(identifier_table_intern(&self, "Apple", 5) != 0);
	ASSERT(identifier_table_intern(&self, "Apples", 6) != 0);
	ASSERT(identifier_table_intern(&self, "Appleza", 7) != 0);

	for (size_t i = 0; i < self.identifiers.capacity; ++i) {
		if (self.slots.ptr[i] == 0) {
			continue;
		}

		// printf("slot %03u: %s\n", self.slots.ptr[i], identifier_table_to_string(&self, self.slots.ptr[i]));
	}

	identifier_table_free(&self);
}

void generate_random_string(char *dest, size_t length) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    size_t charset_size = sizeof(charset) - 1; // Exclude the trailing '\0'

    for (size_t i = 0; i < length; i++) {
        int key = rand() % charset_size;
        dest[i] = charset[key];
    }
    dest[length] = '\0'; // Null-terminate the string
}

TEST(identifier_table_regrow)
{
	srand((unsigned int)time(NULL));


	struct IdentifierTable self = {0};

	ASSERT(identifier_table_init(&self));

	ASSERT(self.identifiers.capacity == 64);
	ASSERT(self.identifiers.capacity == self.slots.capacity);

	size_t entries = 200;

	for (size_t i = 0; i < entries; ++i) {

		size_t length = 64;
		char random_str[length + 1];
		generate_random_string(random_str, length);

		ASSERT(identifier_table_intern(&self, random_str, length) != 0);
	}

	// ASSERT(self.identifiers.capacity == 128);
	// ASSERT(self.identifiers.capacity == self.slots.capacity);

	// size_t count = 0;
	// for (size_t i = 1; i < self.slots.capacity - 1; ++i) {
	// 	if (self.slots.ptr[i] == 0) {
	// 		continue;
	// 	}

	// 	// printf("slot %zu = %03u: %s\n", i, self.slots.ptr[i], identifier_table_to_string(&self, self.slots.ptr[i]));
	// 	++count;
	// }

		// printf("%zu vs %zu\n", self.identifiers.length - 1, entries);


	ASSERT(self.identifiers.length - 1 == entries);


	ASSERT(identifier_table_intern(&self, "Hello", 5) == identifier_table_intern(&self, "Hello", 5));


	// printf("total %zu\n", count);

	identifier_table_free(&self);
}

TEST(keyword_map)
{
	struct KeywordMap self = {0};
	keyword_map_init(&self);

	for (size_t i = 0; i < TOKEN_KIND_LENGTH; ++i) {
		// printf("%zu = %s\n", i, token_kind_to_string((enum TokenKind)i));
	}

}

TEST(identifier_table_keywords)
{
	struct IdentifierTable self = {0};
	ASSERT(identifier_table_init(&self));

	struct KeywordMap kw_map = {0};
	keyword_map_init(&kw_map);

	ASSERT(identifier_table_populate_keywords(&self, &kw_map));

	// printf("token! %s\n", identifier_table_to_string_token(&self, TOKEN_KW_IF));

	for (size_t i = 0; i < TOKEN_KIND_LENGTH; ++i)
	{
		if (kw_map.kinds[i] == TOKEN_UNKNOWN) {
			continue;
		}

		ASSERT(kw_map.kinds[i] != TOKEN_UNKNOWN);

		const char *str = identifier_table_to_string(&self, i);
		const char *tok = token_kind_to_string(kw_map.kinds[i]);

		// printf("%u : %s == %s\n", self.slots.ptr[i], str, tok);
		ASSERT(strlen(str) == strlen(tok));

		// printf("%s %s\n", str, tok);
		ASSERT(memcmp(str, tok, self.identifiers.ptr[i].length) == 0);
	}

	identifier_table_free(&self);
}