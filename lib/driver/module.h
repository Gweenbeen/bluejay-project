// Copyright (c) 2026 Justin Wallace
// module.h - Compilation unit

#pragma once

#include "support/array.h"
#include "source/source.h"
#include "lexer/token.h"
#include "ast/ast.h"

// Module :: Compilation unit
struct Module
{
	const char *file_name;

	struct Source source;
	struct TokenStream tokens;
	struct ASTContext ast;
};

struct ModuleArray
{
	ARRAY_DEFINE_HEADER(struct Module);
};
ARRAY_DEFINE_IMPL(struct ModuleArray, module_array, struct Module);