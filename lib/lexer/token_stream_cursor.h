// Copyright (c) 2026 Justin Wallace
// token_stream.h - Tokens

#pragma once

#include "token.h"

// TokenStreamCursor :: Moves between TokenStream
struct TokenStreamCursor
{
	struct TokenStream *tokens;
	size_t current;
};