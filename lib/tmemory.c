// tmemory.c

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
	.b_alloc = libc_malloc,
	.b_realloc = libc_realloc,
	.b_free = libc_free,
};

extern struct MemoryStats MEMORY_STATS = {0};