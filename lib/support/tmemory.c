// Copyright (c) 2026 Justin Wallace
// tmemory.c - From tmemory.h

#include "tmemory.h"
#include <assert.h>
#include <stdlib.h>

extern void *libc_malloc(void *handle, size_t bytes)
{
	(void)handle;
	return malloc(bytes);
}

extern void *libc_realloc(void *handle, void *ptr, size_t bytes)
{
	(void)handle;
	return realloc(ptr, bytes);
}

extern void libc_free(void *handle, void *ptr)
{
	(void)handle;
	free(ptr);
}

static void *deflibc_malloc(void *handle, size_t bytes)
{
	assert(handle != nullptr);

	struct AllocatorStats *stats = (struct AllocatorStats *)handle;

	++stats->num_allocs;
	stats->bytes += bytes;

	if (bytes > stats->peak_bytes) {
		stats->peak_bytes = bytes;
	}

	return malloc(bytes);
}

extern void *deflibc_realloc(void *handle, void *ptr, size_t bytes)
{
	assert(handle != nullptr);

	struct AllocatorStats *stats = (struct AllocatorStats *)handle;

	++stats->num_reallocs;
	stats->bytes += bytes;

	if (bytes > stats->peak_bytes) {
		stats->peak_bytes = bytes;
	}

	return realloc(ptr, bytes);
}

extern void deflibc_free(void *handle, void *ptr)
{
	assert(handle != nullptr);

	struct AllocatorStats *stats = (struct AllocatorStats *)handle;

	++stats->num_frees;

	free(ptr);
}

extern struct AllocatorBase DEFAULT_ALLOCATOR = {
	.handle = nullptr,
	.base_alloc = deflibc_malloc,
	.base_realloc = deflibc_realloc,
	.base_free = deflibc_free,
};

extern struct AllocatorStats ALLOCATION_STATS = {0};