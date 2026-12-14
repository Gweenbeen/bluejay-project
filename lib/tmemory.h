// common.h

#pragma once

#include <stddef.h>

struct MemoryStats
{
	size_t num_allocs;
	size_t num_reallocs;
	size_t num_frees;

	size_t bytes;
};

struct AllocatorBase
{
	void *handle;

	void* (*b_alloc)(void *handle, size_t);
	void* (*b_realloc)(void *handle, void *, size_t);
	void (*b_free)(void *handle, void *);
};

extern void *libc_malloc(void *handle, size_t bytes);
extern void *libc_realloc(void *handle, void *ptr, size_t bytes);
extern void libc_free(void *handle, void *ptr);

extern struct AllocatorBase DEFAULT_ALLOCATOR;
extern struct MemoryStats MEMORY_STATS;

#define MALLOC(bytes__) \
	DEFAULT_ALLOCATOR.b_alloc(nullptr, bytes__)

#define REALLOC(ptr__, bytes__) \
	DEFAULT_ALLOCATOR.b_realloc(nullptr, ptr__, bytes__)

#define FREE(ptr__) \
	DEFAULT_ALLOCATOR.b_free(nullptr, ptr__)