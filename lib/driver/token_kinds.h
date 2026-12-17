// Copyright (c) 2026 Justin Wallace
// token_kinds.h - Token constants

#pragma once

#include <stddef.h>

// TokenKind :: Token constants from "token_defines.h"
enum TokenKind
{
	#define DEFINE_TOKEN(name, t) TOKEN_##t, 
	#include "driver/token_defines.h"
	#undef DEFINE_TOKEN

	TOKEN_KIND_LENGTH,
};

// Returns the name of a token as a string literal
extern const char *token_kind_to_string(enum TokenKind kind);
extern enum TokenKind token_kind_from_string(const char *string, size_t length);