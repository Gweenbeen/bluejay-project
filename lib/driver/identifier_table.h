// Copyright (c) 2026 Justin Wallace
// identifier_table.h - Table for string interning

#pragma once

#include "token_kinds.h"
#include "support/hash.h"
#include "support/tmemory.h"
#include <stddef.h>
#include <stdint.h>

typedef uint32_t StringID;

// StringBuffer :: Growable buffer that stores densely packed array of strings. Strings are 
// separated by a null terminator.
struct StringBuffer
{
	char *ptr;
	size_t length;
	size_t capacity;
};

// IdentifierInfo :: Represents a keyword or an identifier in a StringBuffer
struct IdentifierInfo
{
	uint32_t hash;

	// Offset in StringBuffer
	uint32_t offset;

	// Length of string
	uint32_t length;
};

// IdentifierInfoArray :: Contiguous array of IdentifierInfo
struct IdentifierInfoArray
{
	struct IdentifierInfo *ptr;
	size_t length;
	size_t capacity;
};

// SlotMap :: Hashed map of indices, where each entry is the index of an IdentifierInfo
struct SlotMap
{
	uint32_t *ptr;
	size_t capacity;
};

// IdentifierTable :: Table that stores keywords and identifiers as integers
struct IdentifierTable
{
	struct IdentifierInfoArray identifiers;
	struct SlotMap slots;
	struct StringBuffer strings;
};

// KeywordMap :: Array representation of TokenKind keywords, where every value corresponds to the 
// index of an IdentifierInfo
struct KeywordMap
{
	enum TokenKind kinds[TOKEN_KIND_LENGTH];
};

extern bool string_buffer_init(struct StringBuffer *self, size_t capacity);

extern void string_buffer_free(struct StringBuffer *self);

extern bool string_buffer_append(
	struct StringBuffer *self, 
	const char *string, 
	size_t length, 
	uint32_t *offset);

extern const char *string_buffer_at_offset(const struct StringBuffer *self, uint32_t offset);

extern bool identifier_info_array_init(struct IdentifierInfoArray *self, size_t capacity);

extern void identifier_info_array_free(struct IdentifierInfoArray *self);

extern bool identifier_info_array_grow(struct IdentifierInfoArray *self, size_t new_capacity);

extern bool identifier_info_array_push_back(struct IdentifierInfoArray *self, struct IdentifierInfo *item);

extern bool slot_map_init(struct SlotMap *self, size_t capacity);

extern void slot_map_free(struct SlotMap *self);

extern bool slot_map_add(struct SlotMap *self, size_t index, uint32_t item);

extern bool identifier_table_init(struct IdentifierTable *self);

extern void identifier_table_free(struct IdentifierTable *self);

extern uint32_t identifier_table_insert(
	struct IdentifierTable *self, 
	const char *string, 
	size_t length);

extern bool identifier_table_rehash(struct IdentifierTable *self, size_t new_capacity);

extern uint32_t identifier_table_intern(
	struct IdentifierTable *self, 
	const char *string, 
	size_t length);

extern const char *identifier_table_to_string(const struct IdentifierTable *self, uint32_t id);

extern bool identifier_table_populate_keywords(struct IdentifierTable *self, struct KeywordMap *keywords);

extern void keyword_map_init(struct KeywordMap *self);