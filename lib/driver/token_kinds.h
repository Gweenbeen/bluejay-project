// Copyright (c) 2026 Justin Wallace
// token_kinds.h - Kinds of tokens

#pragma once

#include <stddef.h>

enum TokenKind
{
	#define DEFINE_TOKEN(name, t) TOKEN_##t, 
	#include "driver/token_defines.h"
	#undef DEFINE_TOKEN

	TOKEN_KIND_LENGTH,
};

extern const char *token_kind_to_string(enum TokenKind kind);

// extern int token_kinds[];
// extern size_t token_kinds_length;