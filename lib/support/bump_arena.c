// bump_arena.c - From 'bump_arena.h'

#include "support/bump_arena.h"
#include "support/tmemory.h"
#include "support/common.h"
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

static constexpr size_t BUMP_ARENA_DEFAULT_INITIAL_CAPACITY = 4;

// above_capacity :: Returns true if BumpArenaBlock exceeds capacity
static bool above_capacity(struct BumpArenaBlock *self, size_t bytes);

extern struct BumpArenaBlock *bump_arena_block_make(size_t capacity)
{
	struct BumpArenaBlock *self = MALLOC(sizeof(struct BumpArenaBlock));

	self->used = 0;
	self->capacity = (capacity > 0) ? 
		capacity : 32;

	self->ptr = MALLOC(self->capacity);
	self->next = nullptr;

	return self;
}

extern void bump_arena_block_free(struct BumpArenaBlock *self)
{
	assert(self != nullptr);

	if (self->ptr != nullptr) {
		FREE((void *)self->ptr);
	}

	self->used = 0;
	self->capacity = 0;
}

extern void bump_arena_block_add(struct BumpArenaBlock *to, struct BumpArenaBlock *from)
{
	assert(to != nullptr);
	assert(from != nullptr);

	to->next = from;
}

extern void *bump_arena_block_alloc(struct BumpArenaBlock *self, size_t bytes)
{
	assert(self != nullptr);

	if (bytes == 0) {
		return nullptr;
	}

	const uint8_t *ptr = &(self->ptr[self->used]);

	self->used += bytes;

	return (void *)ptr;
}

extern bool bump_arena_init(struct BumpArena *self, size_t initial_capacity)
{
	assert(self != nullptr);

	self->initial_capacity = (initial_capacity > 0) ? 
		initial_capacity : BUMP_ARENA_DEFAULT_INITIAL_CAPACITY;

	self->tail = nullptr;
	self->head = self->tail;

	return true;
}

extern void bump_arena_free(struct BumpArena *self)
{
	assert(self != nullptr);

	struct BumpArenaBlock *current = self->tail;

	while (current != nullptr) {
		struct BumpArenaBlock *next = current->next;

		bump_arena_block_free(current);

		FREE(current);

		current = next;
	}
}

extern void bump_arena_push_block(struct BumpArena *self, size_t bytes)
{
	assert(self != nullptr);

	struct BumpArenaBlock *block = bump_arena_block_make(bytes);

	bump_arena_block_add(self->head, block);

	self->head = block;
}

extern void *bump_arena_alloc(struct BumpArena *self, size_t bytes)
{
	assert(self != nullptr);

	if (bytes == 0) {
		return nullptr;
	}

	if (self->tail == nullptr) {
		self->tail = bump_arena_block_make(self->initial_capacity);
		self->head = self->tail;
	}

	if (above_capacity(self->head, bytes)) {
		bump_arena_push_block(self, bytes);
	}

	if (self->head->capacity * 2 > bytes) {
		self->head->capacity += bytes;
	}

	self->head->capacity *= 2;

	return bump_arena_block_alloc(self->head, self->head->capacity);
}


static bool above_capacity(struct BumpArenaBlock *self, size_t bytes)
{
	assert(self != nullptr);
	assert(bytes != 0);

	return ((self->used + bytes) > self->capacity);
}