// Copyright (c) 2026 Justin Wallace
// array.h - Dynamic array API

#pragma once

#include "tmemory.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

static constexpr size_t ARRAY_DEFAULT_CAPACITY = 4;

// Array :: Dynamic contiguous array 
#define ARRAY_DEFINE_HEADER(type__) \
	type__ *ptr; \
	size_t length; \
	size_t capacity

// NOTE: i hate this language
#define ARRAY_DEFINE_IMPL(struct__, alias__, type__) \
	static inline bool alias__##_init(struct__ *self, size_t initial_capacity); \
	static inline void alias__##_free(struct__ *self); \
	static inline type__ *alias__##_at(struct__ *self, size_t index); \
	static inline bool alias__##_place(struct__ *self, size_t index, type__ *item); \
	static inline bool alias__##_reserve(struct__ *self, size_t new_capacity); \
	static inline type__ *alias__##_push_back_ptr(struct__ *self, type__ *item); \
	static inline type__ *alias__##_push_back(struct__ *self, type__ item); \
	static inline type__ *alias__##_pop_back(struct__ *self); \
	static inline bool alias__##_append(struct__ *self, type__ *items, size_t length); \
	\
	static inline bool alias__##_init(struct__ *self, size_t initial_capacity) \
	{ \
		self->length = 0; \
		self->capacity = (initial_capacity > 0) ? initial_capacity : ARRAY_DEFAULT_CAPACITY; \
	 \
		self->ptr = MALLOC(sizeof(type__) * self->capacity); \
	 \
		if (self->ptr == nullptr) { \
			return false; \
		} \
	 \
		return true; \
	} \
	 \
	static inline void alias__##_free(struct__ *self) \
	{ \
		if (self->ptr != nullptr) { \
			FREE(self->ptr); \
		} \
	 \
		self->ptr = nullptr; \
		self->length = 0; \
		self->capacity = 0; \
	} \
	 \
	static inline type__ *alias__##_at(struct__ *self, size_t index) \
	{ \
		if (index >= self->capacity) { \
			return nullptr; \
		} \
		return &(self->ptr[index]); \
	} \
	 \
	static inline bool alias__##_place(struct__ *self, size_t index, type__ *item) \
	{ \
		if (index >= self->capacity) { \
			return false; \
		} \
	 \
		self->ptr[index] = *item; \
	 \
		return true; \
	} \
	 \
	static inline bool alias__##_reserve(struct__ *self, size_t new_capacity) \
	{ \
		if (new_capacity <= self->capacity) { \
			return true; \
		} \
	 \
		type__ *new_ptr = REALLOC(self->ptr, sizeof(type__) * new_capacity); \
	 \
		if (new_ptr == nullptr) { \
			return false; \
		} \
	 \
		self->ptr = new_ptr; \
	 \
		self->capacity = new_capacity; \
	 \
		return true; \
	} \
	 \
	static inline type__ *alias__##_push_back_ptr(struct__ *self, type__ *item) \
	{ \
		type__ nitem = *item; \
	 \
		if (self->length >= self->capacity) { \
			if (!alias__##_reserve(self, self->capacity * 2)) { \
				return nullptr; \
			} \
		} \
	 \
		if (!alias__##_place(self, self->length, &nitem)) { \
			return nullptr; \
		} \
	 \
		++self->length; \
	 \
		return &(self->ptr[self->length - 1]); \
	} \
	 \
	static inline type__ *alias__##_push_back(struct__ *self, type__ item) \
	{ \
		return alias__##_push_back_ptr(self, &item); \
	} \
	 \
	static inline type__ *alias__##_pop_back(struct__ *self) \
	{ \
		if (self->length > 0) { \
			self->length--; \
	 \
			return &(self->ptr[self->length + 1]); \
		} \
		return nullptr; \
	} \
	 \
	 \
	static inline bool alias__##_append(struct__ *self, type__ *items, size_t length) \
	{ \
		for (size_t i = 0; i < length; ++i) { \
			if (!alias__##_push_back_ptr(self, &(items[i]))) { \
				return false; \
			} \
		} \
	 \
		return true; \
	}

#define FOR_EACH(T__, iter__, arr__) \
	for (T__ iter__ = arr__.ptr; iter__ < &(arr__.ptr[arr__.length]); ++iter__)

#define FOR_EACH_PTR(T__, iter__, arr__) \
	for (T__ iter__ = arr__->ptr; iter__ < &(arr__->ptr[arr__->length]); ++iter__)