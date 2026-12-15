// Copyright (c) 2026 Justin Wallace
// main.c - Canonical program entry point

#include "tmemory.h"
#include "driver/compiler.h"
#include <stdio.h>

int main(int argc, const char *argv[])
{
	if (!compiler_run(argc, argv)) {
		fprintf(stderr, "Compilation failed.\n");
		return -1;
	}
	
	return 0;
}