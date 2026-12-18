// type.h - AST node and Semantic type

#pragma once

#include "ast/ast_internal.h"
#include "driver/token_kinds.h"

struct ASTNode;

struct TypeBuiltin
{
	enum TokenKind kind;
};

struct TypeUserDefined
{
	struct ASTNode *base;
	struct ASTNode *arguments;
};

struct TypeQualified
{
	struct ASTNode *base;
	struct ASTNodeList qualifiers;
};

struct TypeArray
{
	struct ASTNode *ident;
	struct ASTNode *size;
};

struct TypeTuple
{
	struct ASTNode *first;
	struct ASTNode *second;
};

struct TypePointer
{
	struct ASTNode *ident;
};

struct TypeLabelAsAddress
{
	struct ASTNode *ident;
};

struct TypeReference
{
	struct ASTNode *ident;
};

struct TypeFunction
{
	struct ASTNode *signature;
};

struct TypeFunctionProto
{
	struct ASTNode *signature;
};