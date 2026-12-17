// Copyright (c) 2026 Justin Wallace
// test_lexer.c

#include "test.h"
#include "lexer/lexer.h"
#include "lexer/token.h"
#include "driver/identifier_table.h"

TEST(lexer)
{
	struct Lexer self = {0};

	const char string[] = "Hello, world!";

	struct IdentifierTable identifiers = {0};
	ASSERT(identifier_table_init(&identifiers));

	struct KeywordMap keywords = {0};
	keyword_map_init(&keywords);

	struct Source source = {0};
	ASSERT(source_load_string(&source, string, sizeof(string)));

	struct TokenStream tokens = {0};
	ASSERT(token_stream_init(&tokens, 16));

	ASSERT(lexer_run(
		&identifiers, 
		&keywords, 
		&source, 
		&tokens)
	);

	// token_stream_print_tokens(&identifiers, &source, &tokens);

	ASSERT(token_stream_at(&tokens, 0)->kind == TOKEN_IDENTIFIER);
	ASSERT(token_stream_at(&tokens, 1)->kind == TOKEN_KW_COMMA);
	ASSERT(token_stream_at(&tokens, 2)->kind == TOKEN_IDENTIFIER);
	ASSERT(token_stream_at(&tokens, 3)->kind == TOKEN_KW_EXCLAMATION);


	identifier_table_free(&identifiers);
	source_free(&source);
	token_stream_free(&tokens);
}

TEST(lexer_operators)
{
	struct Lexer self = {0};

	const char string[] = "++++!++::=`";

	struct IdentifierTable identifiers = {0};
	ASSERT(identifier_table_init(&identifiers));

	struct KeywordMap keywords = {0};
	keyword_map_init(&keywords);

	struct Source source = {0};
	ASSERT(source_load_string(&source, string, sizeof(string)));
	ASSERT(source.length = sizeof(string));

	struct TokenStream tokens = {0};
	ASSERT(token_stream_init(&tokens, 16));

	ASSERT(lexer_run(
		&identifiers, 
		&keywords, 
		&source, 
		&tokens)
	);

	for (size_t i = 0; i < TOKEN_KIND_LENGTH; ++i)
	{
		// printf("%s\n", token_kind_to_string(i));
	}

	token_stream_print_tokens(&identifiers, &source, &tokens);

	ASSERT(token_stream_at(&tokens, 0)->kind == TOKEN_KW_INCREMENT);
	ASSERT(token_stream_at(&tokens, 1)->kind == TOKEN_KW_INCREMENT);
	ASSERT(token_stream_at(&tokens, 2)->kind == TOKEN_KW_EXCLAMATION);
	ASSERT(token_stream_at(&tokens, 3)->kind == TOKEN_KW_INCREMENT);
	ASSERT(token_stream_at(&tokens, 4)->kind == TOKEN_KW_CONST_INITIALIZE);
	ASSERT(token_stream_at(&tokens, 5)->kind == TOKEN_UNKNOWN);


	identifier_table_free(&identifiers);
	source_free(&source);
	token_stream_free(&tokens);
}