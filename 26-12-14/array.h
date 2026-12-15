// Copyright (c) 2026 Justin Wallace
// array.h - Dynamic array API

#pragma once

#include "tmemory.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

static constexpr size_t ARRAY_DEFAULT_CAPACITY = 4;

// Array :: Dynamic contiguous array 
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

	self->ptr = MALLOC(sizeof(int) * self->capacity);

	if (self->ptr == nullptr) {
		return false;
	}

	return true;
}

static void array_free(struct Array *self)
{
	if (self->ptr != nullptr) {
		FREE(self->ptr);
	}

	self->ptr = nullptr;
	self->length = 0;
	self->capacity = 0;
}

static int *array_at(struct Array *self, size_t index)
{
	if (index >= self->capacity) {
		return nullptr;
	}
	return &(self->ptr[index]);
}

static bool array_place(struct Array *self, size_t index, int *item)
{
	if (index >= self->capacity) {
		return false;
	}

	self->ptr[index] = *item;

	return true;
}

static bool array_reserve(struct Array *self, size_t new_capacity)
{
	if (new_capacity <= self->capacity) {
		return true;
	}

	int *new_ptr = REALLOC(self->ptr, sizeof(int) * new_capacity);

	if (new_ptr == nullptr) {
		return false;
	}

	self->ptr = new_ptr;

	self->capacity = new_capacity;

	return true;
}

static int *array_push_back_ptr(struct Array *self, int *item)
{
	int *nitem = item;

	if (self->length >= self->capacity) {
		if (!array_reserve(self, self->capacity * 2)) {
			return nullptr;
		}
	}

	if (!array_place(self, self->length, nitem)) {
		return nullptr;
	}

	++self->length;

	return &(self->ptr[self->length - 1]);
}

static int *array_push_back(struct Array *self, int item)
{
	return array_push_back_ptr(self, &item);
}

static int *array_pop_back(struct Array *self)
{
	if (self->length > 0) {
		self->length--;

		return &(self->ptr[self->length + 1]);
	}
	return nullptr;
}


static bool array_append(struct Array *self, int *items, size_t length)
{
	for (size_t i = 0; i < length; ++i) {
		if (!array_push_back_ptr(self, &(items[i]))) {
			return false;
		}
	}

	return true;
}

#define FOR_EACH(T__, iter__, arr__) \
	for (T__ iter__ = arr__.ptr; iter__ < &(arr__.ptr[arr__.length]); ++iter__)

#define FOR_EACH_PTR(T__, iter__, arr__) \
	for (T__ iter__ = arr__->ptr; iter__ < &(arr__->ptr[arr__->length]); ++iter__)