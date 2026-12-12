// Copyright (c) 2026 Justin Wallace
// array.h - Dynamic contiguous array

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

typedef int T;
struct ArrayTest
{
	T *ptr;
	size_t length;
	size_t capacity;
};

static bool array_init(struct ArrayTest *self)
{
	self->length = 0;
	self->capacity = 4;

	self->ptr = malloc(sizeof(T) * self->capacity);

	return true;
}