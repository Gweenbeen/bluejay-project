// Copyright (c) 2026 Justin Wallace
// options.h - Options parsing

#pragma once

#include "module.h"
#include "support/common.h"
#include <stddef.h>

constexpr static size_t MAX_MODULES = 1024;

enum CompilationMode
{
	COMPILATION_MODE_NONE = 0,
	COMPILATION_MODE_COMPILE,
};

struct Options
{
	enum CompilationMode mode;
	const char *output_path;
};

extern void options_parse(struct Options* self, struct ModuleArray* modules, int argc, const char *argv[]);