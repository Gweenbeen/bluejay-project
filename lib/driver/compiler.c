// Copyright (c) 2026 Justin Wallace
// compiler.c - From compiler.h

#include "compiler.h"
#include "options.h"
#include "lexer/lexer.h"



extern bool compiler_run(int argc, const char *argv[])
{
	struct CompilerContext self = {0};

	identifier_table_init(&self.identifiers);
	module_array_init(&self.modules, 2);

	options_parse(&self.options, &self.modules, argc, argv);

	FOR_EACH (struct Module *, i, self.modules)
	{
		token_stream_init(&i->tokens, 128);

		source_load_file(&i->source, i->file_name);
		lexer_run(&self.identifiers, &i->source, &i->tokens);

		token_stream_print_tokens(&self.identifiers, &i->tokens);

		token_stream_free(&i->tokens);
	}

	module_array_free(&self.modules);

	return true;
}