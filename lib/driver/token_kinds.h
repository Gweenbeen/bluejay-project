// Copyright (c) 2026 Justin Wallace
// token_kinds.h - Kinds of tokens

#pragma once

enum TokenKinds
{
	#define BUILTIN_KEYWORD(name, t) TOKEN_##t, 
	#include "driver/builtin_keywords.h"
	#undef BUILTIN_KEYWORD
};