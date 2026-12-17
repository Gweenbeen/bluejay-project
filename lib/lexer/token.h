// Copyright (c) 2026 Justin Wallace
// token.h - Lexical token

#pragma once

#include "support/array.h"
#include "support/common.h"
#include "source/source.h"
#include "driver/identifier_table.h"
#include "driver/token_kinds.h"
#include <stddef.h>
#include <stdint.h>

// Token :: Lexical token to be used for parsing
struct Token
{
	enum TokenKind kind;

	uint32_t string_id;
	uint32_t source_loc;

	uint32_t offset;
	uint32_t length;
};

struct TokenStream
{
	ARRAY_DEFINE_HEADER(struct Token);
};
ARRAY_DEFINE_IMPL(struct TokenStream, token_stream, struct Token);

static struct Token *token_stream_current(struct TokenStream *self);
static enum TokenKind token_stream_peek(struct TokenStream *self);
static enum TokenKind token_stream_prev(struct TokenStream *self);
static void token_stream_advance(struct TokenStream *self);
static void token_stream_rewind(struct TokenStream *self);
static bool token_stream_is(struct TokenStream *self, enum TokenKind kind);
static bool token_stream_expect(struct TokenStream *self, enum TokenKind kind);

/*
static struct Token *token_stream_current(struct TokenStream *self)
{
	return &(self->ptr[self->current]);
}

static enum TokenKind token_stream_peek(struct TokenStream *self)
{
	if (self->current >= 0 && self->current <= self->length) {
		return self->ptr[self->current + 1].kind;
	}
	return TOKEN_UNKNOWN;
}

static enum TokenKind token_stream_prev(struct TokenStream *self)
{
	if (self->current > 0) {
		return self->ptr[self->current - 1].kind;
	}
	return self->ptr[self->current].kind;
}

static void token_stream_advance(struct TokenStream *self)
{
	if (self->current > 0 && self->current <= self->length) {
		++self->current;
	}
}

static void token_stream_rewind(struct TokenStream *self)
{
	if (self->current > 0) {
		--self->current;
	}
}

static bool token_stream_is(struct TokenStream *self, enum TokenKind kind)
{
	if (self->ptr[self->current].kind == kind) {
		return true;
	}
	return false;
}

static bool token_stream_expect(struct TokenStream *self, enum TokenKind kind)
{
	if (self->ptr[self->current].kind == kind) {
		++self->current;
		return true;
	}
	return false;
}
*/

[[maybe_unused]] static void token_print(
	struct IdentifierTable *table, 
	struct Source *source, 
	struct Token *tok)
{
	if (tok == nullptr) {
		printf("No token!\n");
		return;
	}

	if (tok->kind == TOKEN_EOF) {
		printf("token -1 = EOF\n");
		return;
	}

	const char *string_ident = (tok->string_id != 0) ?
		identifier_table_to_string(table, tok->string_id) : "-";

	const char *string_src = &(source->ptr[tok->offset]);

	printf("|%-8d|%-12d|%-16s|%-16.*s|\n", 
		tok->kind,
		tok->string_id,
		string_ident,
		tok->length, string_src
	);
}

[[maybe_unused]] static void token_stream_print_tokens(
	struct IdentifierTable *table, 
	struct Source *source,
	struct TokenStream *tokens)
{
	printf("|%-8s|%-12s|%-16s|%-16s|\n%s\n",
		"kind",
		"string ID",
		"from table",
		"from source",
		"|--------+------------+----------------+----------------|"
	);
	
	FOR_EACH_PTR (struct Token *, i, tokens) {
		token_print(table, source, i);
	}
}
