// Copyright (c) 2026 Justin Wallace
// options.c - From options.h

#include "options.h"

static const char *default_search_paths[] = {
	".",
};

extern void options_parse(struct Options* self, struct ModuleArray* modules, int argc, const char *argv[])
{
	self->output_path = ".";
	bool compile = false;

	for (size_t i = 1; i < argc; ++i)
	{
		if (argv[i][0] == '-' && i < argc)
		{
			if (argv[i][1] == 'c' && i < argc) {
				++i;

				while (argv[i][0] != '-' && i < argc) {
					if (modules->length > MAX_MODULES) {
						break;
					}

					const char *path = argv[i];

					struct Module module = {
						.file_name = path,
					};

					if (!module_array_push_back(modules, module)) {
						FATAL_ERROR("module_array_push_back failed");
					}

					++i;
				}
			} 

			if (argv[i][1] == 'o' && i < argc) {
				++i;
				self->output_path = argv[i];
			}
		}
		else
		{
			printf("Unexpected entry (%s)\n", argv[i]);
		}
	}
}