// Copyright (c) 2026 Justin Wallace
// compiler.h - Compiler entry point

#pragma once

#include "identifier_table.h"
#include "module.h"
#include "options.h"

 

// CompilerContext :: Application-wide compilation context
struct CompilerContext
{
	struct IdentifierTable identifiers;
	struct KeywordMap keyword_map;

	struct Options options;
	struct ModuleArray modules;
};

extern bool compiler_run(int argc, const char *argv[]);