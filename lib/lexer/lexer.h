// Copyright (c) 2026 Justin Wallace
// lexer.h - Lexical analysis

#pragma once

#include "source/source_cursor.h"

struct Token;
struct TokenSream;
struct Source;

// Lexer :: Tokenizes source
struct Lexer
{
	struct SourceCursor cursor;
	struct TokenStream *tokens;
};

// lexer_run :: Tokenizes an input Source, and populates TokenStream with Token
extern bool lexer_run(struct Source *source, struct TokenStream *tokens);