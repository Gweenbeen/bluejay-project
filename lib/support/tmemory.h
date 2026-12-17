// Copyright (c) 2026 Justin Wallace
// tmemory.h - Memory tracking

#pragma once

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>

struct AllocatorStats
{
	size_t num_allocs;
	size_t num_reallocs;
	size_t num_frees;

	size_t bytes;
	size_t current_bytes;
	size_t peak_bytes;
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
extern struct AllocatorStats ALLOCATION_STATS;

#define MALLOC(bytes__) \
	DEFAULT_ALLOCATOR.base_alloc(&ALLOCATION_STATS, bytes__)

#define REALLOC(ptr__, bytes__) \
	DEFAULT_ALLOCATOR.base_realloc(&ALLOCATION_STATS, ptr__, bytes__)

#define FREE(ptr__) \
	DEFAULT_ALLOCATOR.base_free(&ALLOCATION_STATS, ptr__)

#define KiB(b) ((double)(b) / 1024.0f)
#define MiB(b) (KiB(b) / 1024.0f)
#define GiB(b) (MiB(b) / 1024.0f)
#define TiB(b) (GiB(b) / 1024.0f)

static int format_bytes(uint64_t bytes, char *buf, size_t buf_size) {
    static const char *const units[] = {
        "B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB"
    };
    const size_t num_units = sizeof(units) / sizeof(units[0]);

    size_t unit_idx = 0;
    double size = (double)bytes;

    while (size >= 1024.0 && unit_idx < num_units - 1) {
        size /= 1024.0;
        unit_idx++;
    }

    // Print raw bytes as an integer, and scaled units with 2 decimal places
    if (unit_idx == 0) {
        return snprintf(buf, buf_size, "%llu %s", (unsigned long long)bytes, units[unit_idx]);
    }
    return snprintf(buf, buf_size, "%.2f %s", size, units[unit_idx]);
}

static void allocator_stats_print(struct AllocatorStats *self)
{
	assert(self != nullptr);

	char buf[16];
	format_bytes(self->bytes, buf, 16);

	char peak[16];
	format_bytes(self->peak_bytes, peak, 16);

	printf("%-24s: %zu\n%-24s: %zu\n%-24s: %zu\n%-24s: %s (%zu bytes)\n%-24s: %s (%zu bytes)\n",
		"total allocations", self->num_allocs,
		"total reallocations", self->num_reallocs,
		"total frees", self->num_frees,
		"peak bytes allocated", peak, self->peak_bytes,
		"total bytes allocated", buf, self->bytes
	);
}