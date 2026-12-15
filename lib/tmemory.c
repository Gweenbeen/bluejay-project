// Copyright (c) 2026 Justin Wallace
// tmemory.c - From tmemory.h

#include "tmemory.h"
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

extern struct AllocatorBase DEFAULT_ALLOCATOR = {
	.handle = nullptr,
	.base_alloc = libc_malloc,
	.base_realloc = libc_realloc,
	.base_free = libc_free,
};