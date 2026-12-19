// Copyright (c) 2026 Justin Wallace
// compiler.c - From compiler.h

#include "compiler.h"
#include "options.h"
#include "identifier_table.h"
#include "lexer/lexer.h"
#include "ast/ast.h"
#include "parser/parser.h"
#include "support/tmemory.h"
#include <assert.h>

static bool compiler_init(struct CompilerContext *self);

static void compiler_free(struct CompilerContext *self);


static bool compiler_init(struct CompilerContext *self)
{
	assert(self != nullptr);

	if(!module_array_init(&self->modules, 2)) {
		LOG_ERROR("some error");
		goto failure;
	}

	if (!identifier_table_init(&self->identifiers)) {
		LOG_ERROR(":a");
		goto failure;
	}

	keyword_map_init(&self->keyword_map);

	if (!identifier_table_populate_keywords(
			&self->identifiers, 
			&self->keyword_map)
	) {
		LOG_ERROR("a");
		goto failure;
	}

	return true;

failure:

	compiler_free(self);

	return false;
}

static void compiler_free(struct CompilerContext *self)
{
	assert(self != nullptr);

	module_array_free(&self->modules);
	identifier_table_free(&self->identifiers);
}

static void compile_units(struct CompilerContext *self)
{
	assert(self != nullptr);

	FOR_EACH (struct Module *, i, self->modules)
	{
		if (!source_load_file(&i->source, i->file_name)) {
			LOG_ERROR("token_stream_init");
			break;
		}

		if (!token_stream_init(&i->tokens, 64)) {
			LOG_ERROR("token_stream_init");
			break;
		}

		if (!lexer_run(
				&self->identifiers, 
				&self->keyword_map, 
				&i->source, 
				&i->tokens)
		) {
			LOG_ERROR("lexer");
			break;
		}

		if (!ast_context_init(&i->ast, &self->identifiers)) {
			break;
		}

		if (!parser_run(&i->ast, &i->tokens)) {
			break;
		}

		ast_node_print_tree(i->ast.root, 0);

		token_stream_print_tokens(&self->identifiers, &i->source, &i->tokens);
	}

	FOR_EACH (struct Module *, i, self->modules)
	{
		token_stream_free(&i->tokens);
		source_free(&i->source);
		ast_context_free(&i->ast);
	}
}

extern bool compiler_run(int argc, const char *argv[])
{
	struct CompilerContext self = {0};

	compiler_init(&self);

	options_parse(&self.options, &self.modules, argc, argv);

	compile_units(&self);

	compiler_free(&self);

	allocator_stats_print(&ALLOCATION_STATS);

	return true;
}