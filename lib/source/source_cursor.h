// Copyright (c) 2026 Justin Wallace
// source_cursor.h - Source position

#pragma once

#include "source/source.h"
#include <stddef.h>

// SourceCursor :: Tracks position 
struct SourceCursor
{
	struct Source *source;
	size_t current;
};

static struct SourceCursor source_cursor_make(struct Source *source);
static char source_cursor_current(struct SourceCursor *self);
static char source_cursor_peek(struct SourceCursor *self);
static char source_cursor_prev(struct SourceCursor *self);
static bool source_cursor_advance(struct SourceCursor *self);
static void source_cursor_rewind(struct SourceCursor *self);
static bool source_cursor_is(struct SourceCursor *self, char c);
static bool source_cursor_expect(struct SourceCursor *self, char c);
static bool source_cursor_eof(struct SourceCursor *self);
static const char *source_cursor_at(struct SourceCursor *self, size_t index);
static const char *source_cursor_ptr(struct SourceCursor *self);

static struct SourceCursor source_cursor_make(struct Source *source)
{
	return (struct SourceCursor){
		.source = source,
		.current = 0,
	};
}

static char source_cursor_current(struct SourceCursor *self)
{	
	return self->source->ptr[self->current];
}

static char source_cursor_peek(struct SourceCursor *self)
{
	if (self->current >= 0 && (self->current + 1) <= self->source->length) {
		return self->source->ptr[self->current + 1];
	}
	return '\0';
}

static char source_cursor_prev(struct SourceCursor *self)
{
	if (self->current > 0) {
		return self->source->ptr[self->current - 1];
	}
	return '\0';
}

static bool source_cursor_advance(struct SourceCursor *self)
{
	if (self->current >= 0 && (self->current + 1) <= self->source->length) {
		++self->current;
		return true;
	}
	return false;
}

static void source_cursor_rewind(struct SourceCursor *self)
{
	if (self->current > 0) {
		--self->current;
	}
}

static bool source_cursor_is(struct SourceCursor *self, char c)
{
	if (self->source->ptr[self->current] == c) {
		return true;
	}

	return false;
}

static bool source_cursor_expect(struct SourceCursor *self, char c)
{
	if (self->source->ptr[self->current] == c) {
		++self->current;
		return true;
	}

	return false;
}

static bool source_cursor_eof(struct SourceCursor *self)
{	
	if (self->source->ptr[self->current] == '\0' || self->current >= self->source->length) {
		return true;
	}
	return false;
}

static const char *source_cursor_at(struct SourceCursor *self, size_t index)
{	
	if (index > self->source->length) {
		return nullptr;
	}

	return &(self->source->ptr[index]);
}

static const char *source_cursor_ptr(struct SourceCursor *self)
{	
	if (self->current >= 0) {
		return &(self->source->ptr[self->current]);
	}
	return nullptr;
}
