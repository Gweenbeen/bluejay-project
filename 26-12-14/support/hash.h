// hash.h

#pragma once

#include "support/common.h"

static uint64_t generate_hash(const uint8_t *restrict ptr, size_t length, uint64_t seed0, uint64_t seed1)
{
	uint64_t hash = 14695981039346656037ULL;

	hash ^= seed0;
	hash ^= seed1;

	for(size_t i = 0; i < length; i++) {
		hash ^= ptr[i];
		hash *= 1099511628211ULL;
	}

	return (hash) ? hash : 1;
}

static uint64_t generate_hash_from_string_view(struct StringView *self)
{
	return generate_hash(self->ptr, self->length, 0, 0);
}

static uint64_t generate_hash_from_cstring(const char *string, size_t length)
{
	return generate_hash((uint8_t *)string, length, 0, 0);
}