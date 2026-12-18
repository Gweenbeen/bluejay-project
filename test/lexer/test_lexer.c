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

	// token_stream_print_tokens(&identifiers, &source, &tokens);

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

TEST(lexer_comments)
{
	struct Lexer self = {0};

	const char string[] = 
		"// comment\n"
		"aaa /* multi line comment */ aaa\n"
		"aaa // comment aaa\n"
		"aaa /* */ aaa /*\n\n\n\n*/ aaa";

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

	// token_stream_print_tokens(&identifiers, &source, &tokens);

	ASSERT(token_stream_at(&tokens, 0)->kind == TOKEN_COMMENT);
	ASSERT(token_stream_at(&tokens, 1)->kind == TOKEN_IDENTIFIER);
	ASSERT(token_stream_at(&tokens, 2)->kind == TOKEN_COMMENT);
	ASSERT(token_stream_at(&tokens, 3)->kind == TOKEN_IDENTIFIER);
	ASSERT(token_stream_at(&tokens, 4)->kind == TOKEN_IDENTIFIER);
	ASSERT(token_stream_at(&tokens, 5)->kind == TOKEN_COMMENT);
	ASSERT(token_stream_at(&tokens, 6)->kind == TOKEN_IDENTIFIER);
	ASSERT(token_stream_at(&tokens, 7)->kind == TOKEN_COMMENT);
	ASSERT(token_stream_at(&tokens, 8)->kind == TOKEN_IDENTIFIER);
	ASSERT(token_stream_at(&tokens, 9)->kind == TOKEN_COMMENT);
	ASSERT(token_stream_at(&tokens, 10)->kind == TOKEN_IDENTIFIER);

	identifier_table_free(&identifiers);
	source_free(&source);
	token_stream_free(&tokens);
}

TEST(lexer_numbers)
{
	struct Lexer self = {0};

	const char string[] = 
		"12345\n"
		"0x5aB\n"
		"0o443\n"
		"0b1010\n"
		"0.23\n"
		"0.23f\n"
		"25.100\n"
		"12345.67890\n"
		"000050\n";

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

	// token_stream_print_tokens(&identifiers, &source, &tokens);

	ASSERT(token_stream_at(&tokens, 0)->kind == TOKEN_NUMERIC_LITERAL);
	ASSERT(token_stream_at(&tokens, 1)->kind == TOKEN_NUMERIC_LITERAL);
	ASSERT(token_stream_at(&tokens, 2)->kind == TOKEN_NUMERIC_LITERAL);
	ASSERT(token_stream_at(&tokens, 3)->kind == TOKEN_NUMERIC_LITERAL);
	ASSERT(token_stream_at(&tokens, 4)->kind == TOKEN_NUMERIC_LITERAL);
	ASSERT(token_stream_at(&tokens, 5)->kind == TOKEN_NUMERIC_LITERAL);
	ASSERT(token_stream_at(&tokens, 6)->kind == TOKEN_NUMERIC_LITERAL);
	ASSERT(token_stream_at(&tokens, 7)->kind == TOKEN_NUMERIC_LITERAL);
	ASSERT(token_stream_at(&tokens, 8)->kind == TOKEN_NUMERIC_LITERAL);

	identifier_table_free(&identifiers);
	source_free(&source);
	token_stream_free(&tokens);
}