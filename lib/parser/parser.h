// parser.h - AST construction

#pragma once

#include "token/token.h"

// Parser :: Constructs AST
struct Parser
{
	struct ASTContext *ast;
	struct ScopeContext *scope;

	struct TokenStream *tokens;
};

// parser_run :: Constructs AST
extern void parser_run(struct ASTContext *ast, struct ScopeContext *scope, struct TokenStream *tokens);