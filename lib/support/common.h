// Copyright (c) 2026 Justin Wallace
// common.h - Reusables

#pragma once

#define LOG_ERROR(msg) \
	do { fprintf(stderr, "Error: %s\n", #msg); } while(0)

#define FATAL_ERROR(msg) \
	do { fprintf(stderr, "Fatal Error: %s\n", #msg); exit(-1); } while(0)