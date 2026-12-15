// diagnostics.h - Error handling facilities

#pragma once

#include "diagnostics/error.h"
#include "support/array.h"

// Diagnostic :: Error message
struct Diagnostic
{
	const char *msg;

	// Where the source string begins and ends
	uint32_t column_start;
	uint32_t column_end;

	uint32_t line_start;
	uint32_t line_end;
};

// DiagnosticArray :: Array of 'struct Diagnostic'
struct DiagnosticArray
{
	DEFINE_ARRAY_HEADER(struct Diagnostic);
};

// DiagnosticManager :: Error handller
struct DiagnosticManager
{
	struct DiagnosticArray diags;
};

DEFINE_ARRAY_IMPL(struct DiagnosticArray, diagnostic_array, struct Diagnostic);
static void diagnostic_print(struct Diagnostic *self);
static void diagnostic_manager_init(struct DiagnosticManager *self);
static void diagnostic_manager_free(struct DiagnosticManager *self);
static void diagnostic_manager_push(struct DiagnosticManager *self, struct Diagnostic *diag);


static void diagnostic_print(struct Diagnostic *self)
{
	// 
}

static void diagnostic_manager_init(struct DiagnosticManager *self)
{
	//
}

static void diagnostic_manager_free(struct DiagnosticManager *self)
{
	//
}

static void diagnostic_manager_push(struct DiagnosticManager *self, struct Diagnostic *diag)
{
	//
}
