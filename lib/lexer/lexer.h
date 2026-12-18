// Copyright (c) 2026 Justin Wallace
// lexer.h - Lexical analysis

#pragma once

#include "token.h"
#include "source/source_cursor.h"

struct IdentifierTable;
struct Keywordmap;
struct Source;

// Lexer :: Tokenizes source
struct Lexer
{
	struct IdentifierTable *table;
	struct KeywordMap *keywords;

	struct SourceCursor cursor;
};

// lexer_run :: Tokenizes an input Source, and populates TokenStream with Token
extern bool lexer_run(
	struct IdentifierTable *table, 
	struct KeywordMap *keywords,
	struct Source *source, 
	struct TokenStream *tokens);