// Copyright (c) 2026 Justin Wallace
// lexer.c - From lexer.h

#include "lexer.h"
#include "token.h"
#include "source/source.h"
#include "source/source_cursor.h"
#include "driver/identifier_table.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <ctype.h>

// token_make :: Creates a struct Token
static struct Token token_make(
	struct Lexer *self, 
	enum TokenKind kind, 
	uint32_t string_id, 
	uint32_t offset, 
	uint32_t length);

// skip_whitespace :: Skips all whitespace characters
static void skip_whitespace(struct Lexer *self);

// skip_comment :: Skips comment
static bool skip_comment(struct Lexer *self);

// next_token :: Dispatches the next Token
static struct Token next_token(struct Lexer *self);

// next_keyword_or_identifier :: Returns the next keyword Token or identifier Token
static struct Token next_keyword_or_identifier(struct Lexer *self);

// next_string_literal :: Returns the next string literal Token
static struct Token next_string_literal(struct Lexer *self);

// next_numeric_literal :: Returns the next numeric literal Token
static struct Token next_numeric_literal(struct Lexer *self);

// next_symbol_or_operator :: Returns the next symbol Token or Operator Token
static struct Token next_symbol_or_operator(struct Lexer *self);


extern bool lexer_run(
	struct IdentifierTable *table, 
	struct KeywordMap *keywords,
	struct Source *source, 
	struct TokenStream *tokens)
{
	assert(table != nullptr);
	assert(keywords != nullptr);
	assert(source != nullptr);
	assert(tokens != nullptr);

	struct Lexer self = {
		.table = table,
		.keywords = keywords,
		.cursor = source_cursor_make(source),
	};

	struct Token tok = {0};

	while (source_cursor_current(&self.cursor) != '\0')
	{
		if (source_cursor_eof(&self.cursor)) {
			return false;
		}

		skip_whitespace(&self);
		tok = next_token(&self);

		token_stream_push_back(tokens, tok);
	}

	return true;
}

static struct Token token_make(
	struct Lexer *self, 
	enum TokenKind kind, 
	uint32_t string_id, 
	uint32_t offset, 
	uint32_t length)
{
	assert(self != nullptr);

	return (struct Token){
		.kind = kind,
		.string_id = string_id,
		.source_loc = 0,
		.offset = offset,
		.length = length,
	};
}

static void skip_whitespace(struct Lexer *self)
{
	assert(self != nullptr);

	while (isspace(source_cursor_current(&self->cursor)) || 
		   source_cursor_is(&self->cursor, '\t')
	) {
		if (source_cursor_eof(&self->cursor)) {
			break;
		}

		source_cursor_advance(&self->cursor);
	}
}

static bool skip_comment(struct Lexer *self)
{
	assert(self != nullptr);

	if (source_cursor_is(&self->cursor, '/'))
	{
		if (source_cursor_peek(&self->cursor) == '*')
		{
			source_cursor_advance(&self->cursor);
			source_cursor_advance(&self->cursor);

			while (!source_cursor_eof(&self->cursor))
			{
				if (source_cursor_is(&self->cursor, '*') && 
					source_cursor_peek(&self->cursor) == '/'
				) {
					source_cursor_advance(&self->cursor);
					source_cursor_advance(&self->cursor);
					break;
				}

				source_cursor_advance(&self->cursor);
			}

			if (source_cursor_eof(&self->cursor)) {
				LOG_ERROR("Unterminated comment");
			}

			return true;
		}

		if (source_cursor_peek(&self->cursor) == '/')
		{
			source_cursor_advance(&self->cursor);
			source_cursor_advance(&self->cursor);

			while (!source_cursor_is(&self->cursor, '\n'))
			{
				if (source_cursor_eof(&self->cursor)) {
					return true;
				}

				source_cursor_advance(&self->cursor);
			}

			source_cursor_advance(&self->cursor);

			return true;
		}
	}

	return false;
}

static struct Token next_token(struct Lexer *self)
{
	assert(self != nullptr);

	if (skip_comment(self)) {
		return token_make(self, TOKEN_COMMENT, 0, 0, 0);
	} 

	skip_whitespace(self);

	struct Token tok = {0};

	if (source_cursor_eof(&self->cursor)) {
		tok.kind = TOKEN_EOF;
		return tok;
	}

	// Keyword or identifier
	if (isalpha(source_cursor_current(&self->cursor)) || 
		source_cursor_is(&self->cursor, '_')
	) {
		return next_keyword_or_identifier(self);
	}

	// String literal
	// if (source_cursor_is(&self->cursor, '\"')) {
	// 	return next_string_literal(self);
	// }

	// Numeric literal
	if (isdigit(source_cursor_current(&self->cursor))) {
		return next_numeric_literal(self);
	}

	// Either symbol, operator, or UNDEFINED
	return next_symbol_or_operator(self);
}

static struct Token next_keyword_or_identifier(struct Lexer *self)
{
	assert(self != nullptr);

	size_t start = self->cursor.current;
	enum TokenKind kind = TOKEN_IDENTIFIER;

	while (isalnum(source_cursor_current(&self->cursor)) || 
		   source_cursor_is(&self->cursor, '_')
	) {
		if (source_cursor_eof(&self->cursor)) {
			break;
		}

		source_cursor_advance(&self->cursor);
	}

	const char *string = source_cursor_at(&self->cursor, start);
	size_t length = self->cursor.current - start;

	uint32_t string_id = identifier_table_intern(self->table, string, length);

	if (string_id < TOKEN_KIND_LENGTH &&
		self->keywords->kinds[string_id] != TOKEN_UNKNOWN) {
		kind = self->keywords->kinds[string_id];
	}

	return token_make(self, kind, string_id, start, length);
}

static struct Token next_string_literal(struct Lexer *self)
{
	source_cursor_advance(&self->cursor);

	size_t start = self->cursor.current;
	while (source_cursor_is(&self->cursor, '\"')) {
		if (source_cursor_eof(&self->cursor)) {
			break;
		}

		source_cursor_advance(&self->cursor);
	}

	size_t length = self->cursor.current - start;

	struct Token tok = token_make(self, TOKEN_STRING_LITERAL, 0, start, length);

	source_cursor_advance(&self->cursor);

	return tok;
}

static struct Token next_numeric_literal(struct Lexer *self)
{
	assert(self != nullptr);

	size_t start = self->cursor.current;
	enum TokenKind kind = TOKEN_NUMERIC_LITERAL;

	if (source_cursor_is(&self->cursor, '0') &&
		source_cursor_peek(&self->cursor) == 'x' ||
		source_cursor_peek(&self->cursor) == 'X' ||
		source_cursor_peek(&self->cursor) == 'b' ||
		source_cursor_peek(&self->cursor) == 'B' ||
		source_cursor_peek(&self->cursor) == 'o' ||
		source_cursor_peek(&self->cursor) == 'O'
	) {
		// Alternate integer notation
		source_cursor_advance(&self->cursor);

		switch (source_cursor_current(&self->cursor))
		{
		case 'x':
		case 'X':
			// Hexadecimal
			source_cursor_advance(&self->cursor);

			while (isdigit(source_cursor_current(&self->cursor)) || 
				   source_cursor_is(&self->cursor, 'a') ||
				   source_cursor_is(&self->cursor, 'A') ||
				   source_cursor_is(&self->cursor, 'b') ||
				   source_cursor_is(&self->cursor, 'B') ||
				   source_cursor_is(&self->cursor, 'c') ||
				   source_cursor_is(&self->cursor, 'C') ||
				   source_cursor_is(&self->cursor, 'd') ||
				   source_cursor_is(&self->cursor, 'D') ||
				   source_cursor_is(&self->cursor, 'e') ||
				   source_cursor_is(&self->cursor, 'E') ||
				   source_cursor_is(&self->cursor, 'f') ||
				   source_cursor_is(&self->cursor, 'F')
			) {
				if (source_cursor_eof(&self->cursor)) {
					break;
				}

				source_cursor_advance(&self->cursor);
			}

			break;
		case 'b':
		case 'B':
			// Binary
			source_cursor_advance(&self->cursor);

			while (source_cursor_is(&self->cursor, '0') ||
				   source_cursor_is(&self->cursor, '1')
			) {
				if (source_cursor_eof(&self->cursor)) {
					break;
				}

				source_cursor_advance(&self->cursor);
			}

			break;
		case 'o':
		case 'O':
			// Octal
			source_cursor_advance(&self->cursor);

			while (source_cursor_is(&self->cursor, '0') ||
				   source_cursor_is(&self->cursor, '1') ||
				   source_cursor_is(&self->cursor, '2') ||
				   source_cursor_is(&self->cursor, '3') ||
				   source_cursor_is(&self->cursor, '4') ||
				   source_cursor_is(&self->cursor, '5') ||
				   source_cursor_is(&self->cursor, '6') ||
				   source_cursor_is(&self->cursor, '7')
			) {
				if (source_cursor_eof(&self->cursor)) {
					break;
				}

				source_cursor_advance(&self->cursor);
			}

			break;
		default:
			break;
		}
	}
	else
	{
		while (isalnum(source_cursor_current(&self->cursor)) || 
			   source_cursor_is(&self->cursor, '\'')
		) {
			if (source_cursor_eof(&self->cursor)) {
				break;
			}

			source_cursor_advance(&self->cursor);
		}
	}

	if (source_cursor_is(&self->cursor, '.'))
	{
		// Non-integer
		source_cursor_advance(&self->cursor);

		while (isdigit(source_cursor_current(&self->cursor)) ||
			source_cursor_is(&self->cursor, '\'')
		) {
			if (source_cursor_eof(&self->cursor)) {
				break;
			}

			source_cursor_advance(&self->cursor);
		}

		if (source_cursor_is(&self->cursor, 'f') || source_cursor_is(&self->cursor, 'F')) {
			// Explicit Floating-point literal
			source_cursor_advance(&self->cursor);
		}
	}

	size_t length = self->cursor.current - start;

	source_cursor_advance(&self->cursor);

	return token_make(self, kind, 0, start, length);
}

static enum TokenKind symbol_kind(struct Lexer *self, size_t start)
{
	assert(self != nullptr);

	enum TokenKind kind = TOKEN_UNKNOWN;
	const char *ptr = source_cursor_at(&self->cursor, start);

	if (source_cursor_peek(&self->cursor) != '\0') {
		source_cursor_advance(&self->cursor);

		if (source_cursor_peek(&self->cursor) != '\0') {
			source_cursor_advance(&self->cursor);

			kind = token_kind_from_string(ptr, 3);
			if (kind != TOKEN_UNKNOWN) {
				return kind;
			}

			source_cursor_rewind(&self->cursor);
		}

		kind = token_kind_from_string(ptr, 2);
		if (kind != TOKEN_UNKNOWN) {
			return kind;
		}

		source_cursor_rewind(&self->cursor);
	}

	kind = token_kind_from_string(ptr, 1);

	return kind;
}

static struct Token next_symbol_or_operator(struct Lexer *self)
{
	assert(self != nullptr);

	size_t start = self->cursor.current;
	enum TokenKind kind = symbol_kind(self, start);

	source_cursor_advance(&self->cursor);

	size_t length = self->cursor.current - start;

	return token_make(self, kind, 0, start, length);
}