// Copyright (c) 2026 Justin Wallace
// token_stream_cursor.h - Token cursor

#pragma once

#include "token.h"
#include "driver/token_kinds.h"

// TokenStreamCursor :: Moves between TokenStream
struct TokenStreamCursor
{
	struct TokenStream *tokens;
	size_t current;
};

static struct TokenStreamCursor token_stream_cursor_make(struct TokenStream *tokens);
static enum TokenKind token_stream_cursor_current(struct TokenStreamCursor *self);
static enum TokenKind token_stream_cursor_peek(struct TokenStreamCursor *self);
static enum TokenKind token_stream_cursor_prev(struct TokenStreamCursor *self);
static bool token_stream_cursor_advance(struct TokenStreamCursor *self);
static void token_stream_cursor_rewind(struct TokenStreamCursor *self);
static bool token_stream_cursor_is(struct TokenStreamCursor *self, enum TokenKind t);
static bool token_stream_cursor_expect(struct TokenStreamCursor *self, enum TokenKind t);
static bool token_stream_cursor_eof(struct TokenStreamCursor *self);
static const struct Token *token_stream_cursor_at(struct TokenStreamCursor *self, size_t index);
static const struct Token *token_stream_cursor_ptr(struct TokenStreamCursor *self);

static struct TokenStreamCursor token_stream_cursor_make(struct TokenStream *tokens)
{
	return (struct TokenStreamCursor){
		.tokens = tokens,
		.current = 0,
	};
}

static enum TokenKind token_stream_cursor_current(struct TokenStreamCursor *self)
{	
	return token_stream_at(self->tokens, self->current)->kind;
}

static enum TokenKind token_stream_cursor_peek(struct TokenStreamCursor *self)
{
	if (self->current >= 0 && (self->current + 1) <= self->tokens->length) {
		return token_stream_at(self->tokens, self->current + 1)->kind;
	}
	return '\0';
}

static enum TokenKind token_stream_cursor_prev(struct TokenStreamCursor *self)
{
	if (self->current > 0) {
		return token_stream_at(self->tokens, self->current - 1)->kind;
	}
	return '\0';
}

static bool token_stream_cursor_advance(struct TokenStreamCursor *self)
{
	if (self->current >= 0 && (self->current + 1) <= self->tokens->length) {
		++self->current;
		return true;
	}
	return false;
}

static void token_stream_cursor_rewind(struct TokenStreamCursor *self)
{
	if (self->current > 0) {
		--self->current;
	}
}

static bool token_stream_cursor_is(struct TokenStreamCursor *self, enum TokenKind t)
{
	if (token_stream_at(self->tokens, self->current)->kind == t) {
		return true;
	}

	return false;
}

static bool token_stream_cursor_expect(struct TokenStreamCursor *self, enum TokenKind t)
{
	if (token_stream_at(self->tokens, self->current)->kind == t) {
		++self->current;
		return true;
	}

	return false;
}

static bool token_stream_cursor_eof(struct TokenStreamCursor *self)
{	
	if (token_stream_at(self->tokens, self->current)->kind == TOKEN_EOF || 
		self->current >= self->tokens->length
	) {
		return true;
	}
	return false;
}

static const struct Token *token_stream_cursor_at(struct TokenStreamCursor *self, size_t index)
{	
	if (index <= self->tokens->length) {
		return token_stream_at(self->tokens, index);
	}

	return nullptr;
}

static const struct Token *token_stream_cursor_ptr(struct TokenStreamCursor *self)
{	
	if (self->current >= 0) {
		return token_stream_at(self->tokens, self->current);
	}
	return nullptr;
}
