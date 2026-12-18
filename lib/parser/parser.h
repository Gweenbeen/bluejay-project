// parser.h

#pragma once

struct Parser
{
	struct ASTContext *ast;

	struct TokenCursor cursor;
};