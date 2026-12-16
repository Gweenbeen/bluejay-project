// Copyright (c) 2026 Justin Wallace
// source.h - Source contents

#pragma once

#include <stddef.h>

struct Source
{
	char *ptr;
	size_t length;
};

extern bool source_load_file(struct Source *self, const char *path);
extern bool source_load_string(struct Source *self, const char *string, size_t length);
extern void source_free(struct Source *self);