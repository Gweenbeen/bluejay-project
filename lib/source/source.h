// Copyright (c) 2026 Justin Wallace
// source.h - 

#pragma once

struct SourceFile
{
	char *ptr;
	size_t length;
};

static bool source_file_load(struct SourceFile *self)