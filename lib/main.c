// Copyright (c) 2026 Justin Wallace
// main.c - Canonical program entry point

#include "driver/compiler.h"
#include "support/common.h"

int main(int argc, const char *argv[])
{
	if (!compiler_run(argc, argv)) {
		FATAL_ERROR("Compilation failed.\n");
		return -1;
	}
	
	return 0;
}