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

struct FunctionSignature
{
	struct ASTNode *parameters;
	struct ASTNode *return_type;
};

struct ClassSignature
{
	struct ASTNode *ident;
	struct ASTNode *parent;
	struct ASTNode *type_names;
};

// using 
struct ClassTemplateArgument
{
	//
};

struct ClassTemplateArgumentExplicit
{
	//
};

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