// module.h

#pragma once

#include "source/source_file.h"
#include "token/token.h"
#include "lexer/lexer.h"
#include "ast/ast.h"
#include "parser/parser.h"
#include "support/array.h"

// Module :: A single compilation unit
struct Module
{
	// TODO: Move to SourceFile 
	const char *input_path;

	// Source file
	struct SourceFile source;

	// Tokens
	struct TokenStream tokens;

	// AST 
	struct ASTContext ast;

	// Scope
	struct ScopeContext *scope;

	// struct Config config;
};

// ModuleArray :: Array of Module
struct ModuleArray
{
	DEFINE_ARRAY_HEADER(struct Module);
};

DEFINE_ARRAY_IMPL(struct ModuleArray, module_array, struct Module);