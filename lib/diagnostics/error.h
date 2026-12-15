// error.h - All error constants

#pragma once

enum ErrorType
{
	ERROR_SEMANTIC,
	ERROR_SYNTAX,
	ERROR_RUNTIME,
};

enum ErrorSeverity
{
	ERROR_SEVERITY_NOTE,
	ERROR_SEVERITY_WARNING,
	ERROR_SEVERITY_EXCEPTION,
	ERROR_SEVERITY_ERROR,
	ERROR_SEVERITY_FATAL_ERROR,
};

enum ErrorKind
{

#define DEFINE_ERROR(system, name) system##_##name,

#include "diagnostics/error_kinds.h"

#undef ERROR
};

struct Error
{
	uint16_t type 		: 2;
	uint16_t severity 	: 2;
	uint16_t kind 		: 12;
};