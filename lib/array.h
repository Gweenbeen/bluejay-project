// Copyright (c) 2026 Justin Wallace
// array.h - Dynamic contiguous array

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

static constexpr size_t ARRAY_DEFAULT_CAPACITY = 4;

struct Array
{
	int *ptr;
	size_t length;
	size_t capacity;
};

static bool array_init(struct Array *self, size_t initial_capacity)
{
	self->length = 0;
	self->capacity = (initial_capacity > 0) ? initial_capacity : ARRAY_DEFAULT_CAPACITY;

	self->ptr = malloc(sizeof(int) * self->capacity);

	if (self->ptr == nullptr) {
		return false;
	}

	return true;
}


static void array_free(struct Array *self)
{
	if (self->ptr != nullptr) {
		free(self->ptr);
	}

	self->ptr = nullptr;
	self->length = 0;
	self->capacity = 0;
}

static int *array_at(struct Array *self, size_t index)
{
	if (index > self->capacity) {
		return nullptr;
	}
	return &(self->ptr[index]);
}

static bool array_place(struct Array *self, size_t index, int *item)
{
	if (index > self->capacity) {
		return false;
	}

	self->ptr[index] = *item;

	return true;
}

static int *array_push_back(struct Array *self, int *item)
{
	return nullptr;
}