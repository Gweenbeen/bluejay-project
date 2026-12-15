// compiler.h - Compilation context
#pragma once

#include "driver/options.h"
#include "driver/module.h"

struct CompilerContext
{
	struct Options options;
	struct ModuleArray modules;

	// struct Diagnostics diagnostics;
};

extern bool compiler_run(int argc, const char *argv[]);