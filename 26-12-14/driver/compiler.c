// compiler.c - 

#include "driver/compiler.h"
#include "driver/options.h"
#include "driver/module.h"

#include "diagnostics/diagnostics.h"

#include "source/source_file.h"

#include "token/token.h"
#include "lexer/lexer.h"

#include "ast/ast.h"

#include "parser/parser.h"

#include "support/array.h"
#include "support/stringt.h"
#include <stdio.h>

// compiler_init :: Initializes an instance of CompilerContext
static bool compiler_init(struct CompilerContext *self);

// compiler_cleanup :: Releases an instance of CompilerContext
static void compiler_cleanup(struct CompilerContext *self);

// compiler_compile_modules :: Compiles every module
static bool compiler_compile_modules(struct CompilerContext *self);

// compiler_emit_output :: TODO: Dummy function
static bool compiler_emit_output(struct CompilerContext *self);


extern bool compiler_run(int argc, const char *argv[])
{
	printf("* initializing\n");

	struct CompilerContext self = {0};

	if (!compiler_init(&self)) {
		fprintf(stderr, "Error: failed to initialize CompilerContext\n");
		goto cleanup;
	}

	options_parse(&self.options, &self.modules, argc, argv);

	if (!compiler_compile_modules(&self)) {
		fprintf(stderr, "Error: failed to compile modules\n");
		goto cleanup;
	}

	printf("* success!!!\n");

	if (!compiler_emit_output(&self)) {
		fprintf(stderr, "Error: failed to emit output\n");
		goto cleanup;
	}

cleanup:

	printf("* cleanup\n");

	compiler_cleanup(&self);

	module_array_free(&self.modules);

	return true;
}

static bool compiler_init(struct CompilerContext *self)
{
	ASSERT(self != nullptr);

	if (!module_array_init(&self->modules)) {
		fprintf(stderr, "Error: failed to initialize ModuleArray\n");
		return false;
	}

	return true;
}

static void compiler_cleanup(struct CompilerContext *self)
{
	ASSERT(self != nullptr);

	ARRAY_FOR_EACH (struct Module *, i, self->modules) 
	{
		printf("* cleanup\n");

		ast_context_free(&i->ast);
		token_stream_free(&i->tokens);
		source_file_free(&i->source);
	}
}

static bool compiler_compile_modules(struct CompilerContext *self)
{
	ARRAY_FOR_EACH (struct Module *, i, self->modules)
	{
		printf("* compiling unit \"%s\"\n", i->input_path);

		if (!ast_context_init(&i->ast)) {
			fprintf(stderr, "Error: failed to initialize AST\n");
			return false;
		}

		if (!token_stream_init(&i->tokens)) {
			fprintf(stderr, "Error: failed to initialize Token Stream\n");
			return false;
		}
		
		if (!source_file_load(&i->source, i->input_path)) {
			fprintf(stderr, "Error: failed to load source file\n");
			return false;
		}

		lexer_run(&i->source, &i->tokens); 
		// parser_run(&i->ast, nullptr, &i->tokens);

		token_stream_print_tokens(&i->tokens);

		// ast_node_print_tree(i->ast.root, 0);

		printf("* done!\n");
	}

	return true;
}

static bool compiler_emit_output(struct CompilerContext *self)
{
	struct String write = {0};
	string_init(&write);

	string_append(&write, "Outputting to ");
	string_append(&write, self->options.output_path);
	string_append(&write, "\n\n");

	ARRAY_FOR_EACH (struct Module *, i, self->modules)
	{
		string_append(&write, "Outputting a very cool file from \"");
		string_append(&write, i->input_path);
		string_append(&write, "\"...\n\n");

		ARRAY_FOR_EACH (struct Token *, t, i->tokens) {
			string_append(&write, "token: ");
			string_append_with_length(&write, (const char *)t->source.ptr, t->source.length);
			string_append(&write, "\n");
		}
	}

	string_append(&write, "This is a dummy file. Generated on ");  
	string_append(&write, __TIME__);
	string_append(&write, ".\n");

	FILE *out = fopen(self->options.output_path, "w+");
	fprintf(out, "%.*s\n", (int)write.length, write.ptr);
	fclose(out);

	string_free(&write);

	return true;
}