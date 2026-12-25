// auxiliary - Auxiliary AST nodes

#pragma once

#include "ast/ast_internal.h"
#include "support/common.h"

struct ASTNode;

// AST node representing a path 
struct ImportPath
{
	struct ASTNodeList items;
};

// 
struct FunctionSignature
{
	struct ASTNode *type_names;
	struct ASTNode *parameters;
	struct ASTNode *return_type;
};

struct ClassSignature
{
	struct ASTNode *type_names;
	struct ASTNode *ident;
	struct ASTNode *parent;
};

// typename T
struct TemplateArgument
{
	struct ASTNode *ident;
};

// typename T := int
struct TemplateArgumentExplicit
{
	struct ASTNode *ident;
	struct ASTNode *type;
};

// enum int Numbers { A, B, C }
// Numbers::A
struct EnumSignature
{
	struct ASTNode *ident;
	struct ASTNode *type;
};

struct EnumEntry
{
	struct ASTNode *ident;
	struct ASTNode *expr;
};

struct GenericArgument
{
	struct ASTNode *type;
};

struct GenericArgumentList
{
	struct ASTNodeList items;
};

struct LambdaCapture
{
	enum CaptureKind
	{
		CAPTURE_REFERENCE,
		CAPTURE_VALUE,
	} kind;

	struct ASTNode *ident;
};

struct LambdaCaptureList
{
	struct ASTNodeList items;
};