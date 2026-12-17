// Copyright (c) 2026 Justin Wallace
// token_kinds.c - From token_kinds.h

#include "token_kinds.h"
#include <string.h>

// Array of token names as strings
static const char *token_kind_names[];


extern const char *token_kind_to_string(enum TokenKind kind)
{
	if (kind < TOKEN_KIND_LENGTH) {
		return token_kind_names[kind];
	}
	return nullptr;
}

extern enum TokenKind token_kind_from_string(const char *string, size_t length)
{
	for (size_t i = 0; i < TOKEN_KIND_LENGTH; ++i){
		if (strncmp(token_kind_names[i], 
			string, 
			length) == 0
		) {
			return (enum TokenKind)i;
		}
	}
	return TOKEN_UNKNOWN;
}

static const char *token_kind_names[] = 
{
	#define DEFINE_TOKEN(name, t) #name,
	#define DEFINE_PUNCTUATOR(name, t) name,  
	#include "driver/token_defines.h"
	#undef DEFINE_TOKEN

	nullptr,
};