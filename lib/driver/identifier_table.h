// Copyright (c) 2026 Justin Wallace
// identifier_table.h - Table for string interning

#pragma once

#include "support/hash.h"
#include "support/tmemory.h"
#include <assert.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>

static constexpr size_t STRING_BUFFER_DEFAULT_CAPACITY = 512;

// Regrowable buffer of char
struct StringBuffer
{
	char *ptr;

	size_t length;
	size_t capacity;
};

struct SlotMap
{
	uint32_t *items;
	size_t capacity;
};

// Flat array of offsets
struct IdentifierEntry
{
	uint32_t hash;
	uint32_t offset;
	uint32_t length;
};

struct IdentifierTable
{
	struct IdentifierEntry *items;
	size_t length;
	size_t capacity;

	struct StringBuffer strings;
	struct SlotMap ids;
};

static bool string_buffer_init(struct StringBuffer *self);
static void string_buffer_free(struct StringBuffer *self);
static bool string_buffer_append(struct StringBuffer *self, char *string, size_t length);
static bool slot_map_init(struct SlotMap *self);
static void slot_map_free(struct SlotMap *self);
static void slot_map_rehash(struct SlotMap *self, uint32_t offset);
static bool identifier_table_init(struct IdentifierTable *self);
static void identifier_table_free(struct IdentifierTable *self);
static uint32_t identifier_table_insert(struct IdentifierTable *self, const char *string, size_t length);
static const char *identifier_table_to_string(struct IdentifierTable *self, uint32_t index);


static bool identifier_table_init(struct IdentifierTable *self)
{
	assert(self != nullptr);

	self->length = 0;
	self->capacity = 64;

	self->items = MALLOC(sizeof(struct IdentifierEntry) * self->capacity);

	if (self->items == nullptr) {
		return false;
	}

	memset(self->items, 0, sizeof(struct IdentifierEntry) * self->capacity);

	return true;
}

static void identifier_table_free(struct IdentifierTable *self)
{
	assert(self != nullptr);

	if (self->items != nullptr) {
		free(self->items);
	}

	self->items = nullptr;
	self->length = 0;
	self->capacity = 0;
}

static uint32_t identifier_table_intern(struct IdentifierTable *self, const char *string, size_t length)
{
	struct IdentifierEntry e = {
		.hash = 0,
		.offset = 67,
		.length = length,
	};

	self->items[self->length] = e;

	++self->length;

	return 0;
}

static uint32_t identifier_table_insert(struct IdentifierTable *self, const char *string, size_t length);
static bool identifier_table_populate(struct IdentifierTable *self);
static const char *identifier_table_to_string(struct IdentifierTable *self, uint32_t index);

static bool string_buffer_init(struct StringBuffer *self)
{
	assert(self != nullptr);

	self->length = 0;
	self->capacity = STRING_BUFFER_DEFAULT_CAPACITY;

	self->ptr = MALLOC(self->capacity);

	if (self->ptr == nullptr) {
		return false;
	}

	return true;
}
static void string_buffer_free(struct StringBuffer *self)
{
	assert(self != nullptr);

	if (self->ptr != nullptr) {
		free(self->ptr);
	}

	self->ptr = nullptr;
	self->length = 0;
	self->capacity = 0;
}
static bool string_buffer_append(struct StringBuffer *self, char *string, size_t length)
{
	size_t bytes = self->length + length + 1; // Extra byte for null terminator

	if (bytes >= self->length) {
		size_t new_capacity = self->capacity * 2;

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

	memcpy(&(self->ptr[self->length]), string, length);

	self->ptr[self->length + length] = '\0';

	self->length += length + 1;

	return true;
}

static bool slot_map_init(struct SlotMap *self);
static void slot_map_free(struct SlotMap *self);
static void slot_map_rehash_and_grow(struct SlotMap *self, uint32_t offset);