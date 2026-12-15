// source_file.c - From "source_file.h"

#include "source/source_file.h"
#include "support/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

extern bool source_file_load(struct SourceFile *self, const char *path)
{
	ASSERT(self != nullptr);
	ASSERT(path != nullptr);

	FILE *f = fopen(path, "rb");

	if (f == nullptr) {
		fprintf(stderr, "Error: could not open file\n");
		goto failure;
	}

	fseek(f, 0, SEEK_END); 
	long length = ftell(f);
	fseek(f, 0, SEEK_SET);

	self->length = length;

	char *ptr = malloc(length + 1);

	if (ptr == nullptr) {
		fprintf(stderr, "Error: runtime error\n");
		goto failure;
	}

	size_t read = fread(ptr, 1, length, f);

	if (feof(f)) {
		fprintf(stderr, "Error: early EOF\n");
		goto failure;
	}

	if (ferror(f)) {
		fprintf(stderr, "Error: error reading file\n");
		goto failure;
	}

	ptr[read] = '\0';

	self->ptr = ptr;
	self->length = length;

	fclose(f);

	return true;

failure:

	fclose(f);

	source_file_free(self);

	return false;
}

extern void source_file_free(struct SourceFile *self)
{
	ASSERT(self != nullptr);

	if (self->ptr != nullptr) {
		free((void *)self->ptr);
	}

	self->ptr = nullptr;
	self->length = 0;
}