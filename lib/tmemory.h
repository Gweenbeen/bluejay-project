// Copyright (c) 2026 Justin Wallace
// tmemory.h - Memory tracking

#pragma once

#include <stddef.h>

struct AllocatorStats
{
	size_t num_allocs;
	size_t num_reallocs;
	size_t num_frees;

	size_t bytes;
};

// AllocatorBase - Interface for memory allocators
struct AllocatorBase
{
	void *handle;

	void* (*base_alloc)(void *handle, size_t);
	void* (*base_realloc)(void *handle, void *, size_t);
	void (*base_free)(void *handle, void *);

	struct AllocatorStats stats;
};

extern void *libc_malloc(void *handle, size_t bytes);
extern void *libc_realloc(void *handle, void *ptr, size_t bytes);
extern void libc_free(void *handle, void *ptr);

extern struct AllocatorBase DEFAULT_ALLOCATOR;

#define MALLOC(bytes__) \
	DEFAULT_ALLOCATOR.base_alloc(nullptr, bytes__)

#define REALLOC(ptr__, bytes__) \
	DEFAULT_ALLOCATOR.base_realloc(nullptr, ptr__, bytes__)

#define FREE(ptr__) \
	DEFAULT_ALLOCATOR.base_free(nullptr, ptr__)