// token.h - Lexical token

#pragma once

#include "support/array.h"
#include "support/common.h"
#include "source/source_file.h"

// Token :: Lexical token to be used for parsing
struct Token
{
	// What kind of token
	enum TokenKind
	{	

	#define DEFINE_TOKEN(name, t) t, 
	#include "token/token_kinds.h"
	#undef DEFINE_TOKEN

		// Either a Token that doesn't have a specific kind, or a Token that doesn't have a value
		TOKEN_UNKNOWN,

		TOKEN_IDENTIFIER,
		TOKEN_STRING_LITERAL,
		TOKEN_NUMERIC_LITERAL,
		TOKEN_COMMENT,
		TOKEN_EOF = -1, 
	} kind;

	// ID of symbol within Interner
	uint32_t symbol_id;

	// Location of interned Token within 'SourceFile'
	uint32_t source_loc;

	// TODO: Replace with SourceLocation, and calculate source location through source
	[[maybe_unused]] struct StringView source;
};

// Token :: Array of Token to be used for Parsing
struct TokenStream
{
	DEFINE_ARRAY_HEADER(struct Token);

	size_t current;
};

DEFINE_ARRAY_IMPL(struct TokenStream, token_stream, struct Token);

static struct Token *token_stream_current(struct TokenStream *self);
static enum TokenKind token_stream_peek(struct TokenStream *self);
static enum TokenKind token_stream_prev(struct TokenStream *self);
static void token_stream_advance(struct TokenStream *self);
static void token_stream_rewind(struct TokenStream *self);
static bool token_stream_is(struct TokenStream *self, enum TokenKind kind);
static bool token_stream_expect(struct TokenStream *self, enum TokenKind kind);
[[maybe_unused]] static void token_print(struct Token *tok);
[[maybe_unused]] static void token_stream_print_tokens(struct TokenStream *tokens);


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

[[maybe_unused]] static void token_print(struct Token *tok)
{
	if (tok == nullptr) {
		printf("No token!\n");
		return;
	}

	if (tok->kind == TOKEN_EOF) {
		printf("token -1 = EOF\n");
		return;
	}

	printf("token %03d = %.*s\n", 
		tok->kind,
		(int)tok->source.length, 
		tok->source.ptr
	);
}

[[maybe_unused]] static void token_stream_print_tokens(struct TokenStream *tokens)
{
	ARRAY_FOR_EACH_PTR (struct Token *, i, tokens) {
		token_print(i);
	}
}