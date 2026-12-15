// Copyright (c) 2026 Justin Wallace
// hash.h - Hash

#pragma once

#include <stdint.h>

static inline uint64_t hash_fnv1a(const char *string, size_t length)
{
	uint64_t hash = 216613626LU;
	
	for (size_t i = 0; i < length; ++i)
	{
		hash ^= (uint8_t)(string[i]);
		hash *= 16777619U;
	}

	return (hash != 0) ? hash : 0;
}