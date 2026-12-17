// Copyright (c) 2026 Justin Wallace
// identifier_table.c - From identifier_table.h

#include "identifier_table.h"
#include "support/hash.h"
#include "support/tmemory.h"
#include <assert.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static constexpr size_t STRING_BUFFER_DEFAULT_CAPACITY = 1024;
static constexpr size_t IDENTIFIER_INFO_ARRAY_DEFAULT_CAPACITY = 64;
static constexpr size_t SLOT_MAP_DEFAULT_CAPACITY = 64;
static constexpr float SLOT_MAP_LOAD_FACTOR = 0.75f;
static constexpr uint32_t IDENTIFIER_TABLE_SENTINEL = 0;

static size_t identifier_table_length(const struct IdentifierTable *self);
static bool identifier_table_exceeded_load_factor(const struct IdentifierTable *self);


extern bool string_buffer_init(struct StringBuffer *self, size_t capacity)
{
	assert(self != nullptr);

	self->length = 0;
	self->capacity = (capacity > 0) ?
		capacity : STRING_BUFFER_DEFAULT_CAPACITY;

	self->ptr = MALLOC(self->capacity);

	if (self->ptr == nullptr) {
		return false;
	}

	return true;
}

extern void string_buffer_free(struct StringBuffer *self)
{
	assert(self != nullptr);

	if (self->ptr != nullptr) {
		FREE(self->ptr);
	}

	self->ptr = nullptr;
	self->length = 0;
	self->capacity = 0;
}

extern bool string_buffer_append(
	struct StringBuffer *self, 
	const char *string, 
	size_t length, 
	uint32_t *offset)
{
	assert(self != nullptr);

	size_t bytes = self->length + length + 1; // Plus-one for null terminator character

	if (bytes > self->capacity)
	{
		size_t new_capacity = (self->capacity > 0) ? 
			self->capacity * 2 : STRING_BUFFER_DEFAULT_CAPACITY;

		while (bytes > new_capacity) {
			new_capacity *= 2;
		}

		char *new_ptr = REALLOC(self->ptr, new_capacity);

		if (new_ptr == nullptr) {
			return false;
		}

		self->ptr = new_ptr;
		self->capacity = new_capacity;
	}

	*offset = (uint32_t)self->length;

	char *start = &(self->ptr[self->length]);
	memcpy(start, string, length);

	self->length += length + 1;
	self->ptr[self->length - 1] = '\0';

	return true;
}

extern const char *string_buffer_at_offset(const struct StringBuffer *self, uint32_t offset)
{
	assert(self != nullptr);

	if (offset >= self->length) {
		return nullptr;
	}

	return &(self->ptr[offset]);
}

extern bool identifier_info_array_init(struct IdentifierInfoArray *self, size_t capacity)
{
	assert(self != nullptr);
	
	self->capacity = (capacity > 0) ?
		capacity : IDENTIFIER_INFO_ARRAY_DEFAULT_CAPACITY;

	self->ptr = MALLOC(sizeof(struct IdentifierInfo) * self->capacity);

	if (self->ptr == nullptr) {
		return false;
	}

	memset(self->ptr, 0, sizeof(struct IdentifierInfo) * self->capacity);

	// The first item in the array is reserved as a sentinel value
	self->ptr[IDENTIFIER_TABLE_SENTINEL] = (struct IdentifierInfo){0};

	self->length = 1;

	return true;
}

extern void identifier_info_array_free(struct IdentifierInfoArray *self)
{
	assert(self != nullptr);

	if (self->ptr != nullptr) {
		FREE(self->ptr);
	}

	self->ptr = nullptr;
	self->length = 0;
	self->capacity = 0;
}

extern bool identifier_info_array_grow(struct IdentifierInfoArray *self, size_t new_capacity)
{
	assert(self != nullptr);

	if (new_capacity <= self->capacity) {
		return true;
	}

	struct IdentifierInfo *new_ptr = REALLOC(
		self->ptr, 
		sizeof(struct IdentifierInfo) * new_capacity);

	if (new_ptr == nullptr) {
		return false;
	}

	self->ptr = new_ptr;
	self->capacity = new_capacity;

	return true;
}

extern bool identifier_info_array_push_back(struct IdentifierInfoArray *self, struct IdentifierInfo *item)
{
	assert(self != nullptr);
	assert(item != nullptr);

	struct IdentifierInfo nitem = *item;

	if (self->length >= self->capacity) {
		// Multiply capacity by 2
		if (!identifier_info_array_grow(self, self->capacity * 2)) {
			return false;
		}
	}

	self->ptr[self->length] = nitem;

	++self->length;

	return true;
}

extern bool slot_map_init(struct SlotMap *self, size_t capacity)
{
	assert(self != nullptr);

	self->capacity = (capacity > 0) ?
		capacity : SLOT_MAP_DEFAULT_CAPACITY;

	self->ptr = MALLOC(sizeof(uint32_t) * self->capacity);

	if (self->ptr == nullptr) {
		return false;
	}

	memset(
		self->ptr,
		0, 
		sizeof(uint32_t) * self->capacity);

	return true;
}

extern void slot_map_free(struct SlotMap *self)
{
	assert(self != nullptr);

	if (self->ptr != nullptr) {
		FREE(self->ptr);
	}

	self->ptr = nullptr;
	self->capacity = 0;
}

extern bool slot_map_add(struct SlotMap *self, size_t index, uint32_t item)
{
	assert(self != nullptr);

	if (index >= self->capacity) {
		return false;
	}

	self->ptr[index] = item;

	return true;
}

extern bool identifier_table_init(struct IdentifierTable *self)
{
	assert(self != nullptr);

	if (!string_buffer_init(&self->strings, STRING_BUFFER_DEFAULT_CAPACITY)) {
		goto failure;
	}

	if (!identifier_info_array_init(&self->identifiers, IDENTIFIER_INFO_ARRAY_DEFAULT_CAPACITY)) {
		goto failure;
	}

	if (!slot_map_init(&self->slots, IDENTIFIER_INFO_ARRAY_DEFAULT_CAPACITY)) {
		goto failure;
	}

	return true;

failure:

	identifier_table_free(self);

	return false;
}

extern void identifier_table_free(struct IdentifierTable *self)
{
	assert(self != nullptr);

	identifier_info_array_free(&self->identifiers);
	slot_map_free(&self->slots);
	string_buffer_free(&self->strings);
}

extern uint32_t identifier_table_insert(
	struct IdentifierTable *self, 
	const char *string, 
	size_t length)
{
	assert(self != nullptr);

	uint32_t hash = hash_fnv1a(string, length);
	size_t index = hash % self->slots.capacity;

	for (size_t i = 0; i < self->slots.capacity; ++i)
	{
		uint32_t id = self->slots.ptr[index];

		if (id == 0)
		{
			uint32_t offset = 0;

			if (!string_buffer_append(
					&self->strings, 
					string, 
					length, 
					&offset)
			) {
				return 0;
			}

			struct IdentifierInfo ident = {
				.hash = hash,
				.offset = offset,
				.length = (uint32_t)length,
			};

			uint32_t slot = (uint32_t)self->identifiers.length;

			if (!identifier_info_array_push_back(&self->identifiers, &ident)) {
				return 0;
			}

			if (!slot_map_add(&self->slots, index, slot)) {
				return 0;
			}

			return slot;
		}

		struct IdentifierInfo *e = &(self->identifiers.ptr[id]);
		
		const char *existing = string_buffer_at_offset(&self->strings, e->offset);

		if (e->hash == hash &&
			e->length == length &&
			memcmp(existing, string, length) == 0
		) {
			return id;
		}

		index = (index + 1) % self->slots.capacity;
	}

	printf("gah!\n");
	
	return 0;
}

extern bool identifier_table_rehash(struct IdentifierTable *self, size_t new_capacity)
{
	assert(self != nullptr);

	if (new_capacity <= self->slots.capacity) {
		return true;
	}

	struct SlotMap new_slots = {0};

	if (!slot_map_init(&new_slots, new_capacity)) {
		return false;
	}

	for (size_t id = 0; id < self->identifiers.length; ++id)
	{
		struct IdentifierInfo *item = &(self->identifiers.ptr[id]);
		
		size_t index = item->hash % new_slots.capacity;

		while (new_slots.ptr[index] != 0) {
			index = (index + 1) % new_slots.capacity;
		}

		new_slots.ptr[index] = (uint32_t)id;
	}

	slot_map_free(&self->slots);

	self->slots = new_slots;

	return true;
}

extern uint32_t identifier_table_intern(
	struct IdentifierTable *self, 
	const char *string, 
	size_t length)
{
	assert(self != nullptr);

	if (identifier_table_exceeded_load_factor(self))
	{
		if (!identifier_table_rehash(self, self->slots.capacity * 2)) {
			return 0;
		}
	}

	return identifier_table_insert(self, string, length);
}

extern const char *identifier_table_to_string(const struct IdentifierTable *self, uint32_t id)
{
	assert(self != nullptr);

	if (id > 0 && 
		id <= identifier_table_length(self)
	) {
		return string_buffer_at_offset(&self->strings, self->identifiers.ptr[id].offset);
	}

	return nullptr;
}

extern bool identifier_table_populate_keywords(struct IdentifierTable *self, struct KeywordMap *keywords)
{
	assert(self != nullptr);

	uint32_t id = 0;

	#define DEFINE_KEYWORD(name, t) \
		id = identifier_table_intern(self, #name, sizeof(#name) - 1); \
		if (id == 0) { \
			return false; \
		} \
		keywords->kinds[id] = TOKEN_##t; \

	#include "driver/token_defines.h" 
	#undef DEFINE_KEYWORD

	return true;
}

extern void keyword_map_init(struct KeywordMap *self)
{
	assert(self != nullptr);

	for (size_t i = 0; i < TOKEN_KIND_LENGTH; ++i) {
		self->kinds[i] = TOKEN_UNKNOWN;
	}
}

static size_t identifier_table_length(const struct IdentifierTable *self)
{
	return self->identifiers.length - 1;
}

static bool identifier_table_exceeded_load_factor(const struct IdentifierTable *self)
{
	assert(self != nullptr);

	float load = 
		((float)identifier_table_length(self) / (float)self->slots.capacity);

	if (load >= SLOT_MAP_LOAD_FACTOR) {
		return true;
	}

	return false;
}