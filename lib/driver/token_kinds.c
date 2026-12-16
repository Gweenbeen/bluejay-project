// Copyright (c) 2026 Justin Wallace
// token_kinds.c - From token_kinds.h

#include "token_kinds.h"

static const char *token_kind_names[] = 
{
	#define DEFINE_TOKEN(name, t) #name,  
	#include "driver/token_defines.h"
	#undef DEFINE_TOKEN

	nullptr,
};

extern const char *token_kind_to_string(enum TokenKind kind)
{
	if (kind < TOKEN_KIND_LENGTH) {
		return token_kind_names[kind];
	}
	return nullptr;
}


// extern int token_kind_names[TOKEN_KIND_LENGTH] =
// {
// 	#define DEFINE_KEYWORD(name, t) [TOKEN_##t] = length++,
// 	#include "driver/keywords.h" 
// 	#undef DEFINE_KEYWORD

// };

// extern constexpr size_t token_kinds_length = sizeof(token_kinds) / sizeof(token_kinds[0]);