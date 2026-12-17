// Copyright (c) 2026 Justin Wallace
// source.c - From source.h

#include "source/source.h"
#include "support/common.h"
#include "support/tmemory.h"
#include <assert.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>

extern bool source_load_file(struct Source *self, const char *path)
{
	assert(self != nullptr);
	assert(path != nullptr);

	FILE *f = fopen(path, "rb");

	if (f == nullptr) {
		LOG_ERROR("could not open file\n");
		goto failure;
	}

	fseek(f, 0, SEEK_END); 
	long length = ftell(f);
	fseek(f, 0, SEEK_SET);

	self->length = length;

	char *ptr = MALLOC(length + 1);

	if (ptr == nullptr) {
		LOG_ERROR("runtime error\n");
		goto failure;
	}

	size_t read = fread(ptr, 1, length, f);

	if (feof(f)) {
		LOG_ERROR("early EOF\n");
		goto failure;
	}

	if (ferror(f)) {
		LOG_ERROR("Error: error reading file\n");
		goto failure;
	}

	ptr[read] = '\0';

	self->ptr = ptr;
	self->length = length;

	fclose(f);

	return true;

failure:

	fclose(f);

	return false;
}

extern bool source_load_string(struct Source *self, const char *string, size_t length)
{
	assert(self != nullptr);
	assert(string != nullptr);

	if (length < 1) {
		LOG_ERROR("length < 1");
		return false;
	}

	char *ptr = MALLOC(length);

	if (ptr == nullptr) {
		LOG_ERROR("runtime error");
		return false;
	}

	if (strncpy(ptr, string, length) == nullptr) {
		LOG_ERROR("strncpy failed");
		return false;
	}

	self->ptr = ptr;
	self->length = length;

	return true;
}

extern void source_free(struct Source *self)
{
	assert(self != nullptr);

	if (self->ptr != nullptr) {
		FREE((void *)self->ptr);
	}

	self->ptr = nullptr;
	self->length = 0;
}