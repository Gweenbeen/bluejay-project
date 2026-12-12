// hash_map.h

#pragma once

#include "support/hash.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static constexpr size_t HASH_MAP_DEFAULT_CAPACITY = 4;
static constexpr float HASH_MAP_DEFAULT_LOAD_FACTOR = 0.75f;

struct HashMapEntry
{
	const char *key;
	uint32_t length;
	void *value;

	int16_t probe_distance;
};

struct HashMap
{
	struct HashMapEntry *items;

	size_t length;
	size_t capacity;
};

static bool hash_map_init(struct HashMap *self, size_t capacity);
static void hash_map_free(struct HashMap *self);
static void *hash_map_at(struct HashMap *self, size_t index);
static void hash_map_resize(struct HashMap *self);
static bool hash_map_regrow(struct HashMap *self);
static void hash_map_place(struct HashMap *self, struct HashMapEntry *entry, size_t index);
static void *hash_map_raw_insert(struct HashMap *self, struct HashMapEntry *entry);
static void *hash_map_insert(struct HashMap *self, const char *key, void *value);
static const char *hash_map_search(struct HashMap *self, const char *key);
static bool hash_map_exceeded_load_factor(struct HashMap *self);


static bool hash_map_init(struct HashMap *self, size_t capacity)
{
	self->length = 0;
	self->capacity = (capacity > 0) ? 
		capacity : HASH_MAP_DEFAULT_CAPACITY;

	self->items = malloc(sizeof(struct HashMapEntry) * self->capacity);

	if (self->items == nullptr) {
		goto failure;
	}

	memset(self->items, 0, sizeof(struct HashMapEntry) * self->capacity);

	return true;

failure:

	hash_map_free(self);

	return false;
}

static void hash_map_free(struct HashMap *self)
{
	if (self->items != nullptr) {
		free(self->items);
	}

	self->length = 0;
	self->capacity = 0;
}

static void *hash_map_at(struct HashMap *self, size_t index)
{
	if (index > self->capacity) {
		return nullptr;
	}

	return (void *)&(self->items[index]);
}

static void hash_map_resize(struct HashMap *self)
{
	return;
}

static bool hash_map_regrow(struct HashMap *self)
{
	struct HashMap new_hashmap = {0};

	if (!hash_map_init(&new_hashmap, self->capacity * 2)) {
		return false;
	}

	for (size_t i = 0; i < self->capacity; ++i) {
		struct HashMapEntry *old_entry = &(self->items[i]);

		if (old_entry->key != nullptr) {
			hash_map_raw_insert(&new_hashmap, old_entry);
		}
	}

	hash_map_free(self);

	*self = new_hashmap;

	return true;
}

static void hash_map_place(struct HashMap *self, struct HashMapEntry *entry, size_t index)
{
	self->items[index] = *entry;
}

static void *hash_map_raw_insert(struct HashMap *self, struct HashMapEntry *entry)
{
	hash_map_place(self, entry, self->length);

	++self->length;

	return &(self->items[self->length]);
}

static void *hash_map_insert(struct HashMap *self, const char *key, void *value)
{
	if (hash_map_exceeded_load_factor(self)) {
		hash_map_regrow(self);
	}

	struct HashMapEntry entry = {
		.key = key,
		.length = strlen(key),
		.value = value,
		.probe_distance = 0,
	};

	return hash_map_raw_insert(self, &entry);
}

static const char *hash_map_search(struct HashMap *self, const char *key)
{
	return nullptr;
}

static bool hash_map_exceeded_load_factor(struct HashMap *self)
{
	if (((float)self->length / (float)self->capacity) >= HASH_MAP_DEFAULT_LOAD_FACTOR) {
		return true;
	}
	return false;
}