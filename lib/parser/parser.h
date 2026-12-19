// Copyright (c) 2026 Justin Wallace
// parser.h - Parser

#pragma once

#include "lexer/token_stream_cursor.h"

struct Parser
{
	struct ASTContext *ast;

	struct TokenStreamCursor cursor;
};

extern bool parser_run(
	struct ASTContext *ast,
	struct TokenStream *tokens);