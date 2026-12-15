// auxiliary - Auxiliary AST nodes

#pragma once

#include "ast/ast_internal.h"
#include "support/common.h"

struct ASTNode;
struct Token;

// AST node wrapping the root node of an 'ASTContext'.
struct Program
{
	struct ASTNodeList items;
};

// AST node wrapping an identifier.
struct Identifier
{
	uint32_t str;

	// TODO: Replace with SourceLoc
	struct StringView loc;
};

// AST node representing a path 
struct Path
{
	struct ASTNodeList items;
};

// func ident(...) -> T { }
struct FunctionSignature
{
	struct ASTNode *parameters;
	struct ASTNode *return_type;
};

// class ident { };
// class ident using[T] { };
// class ident inherits parent { };
// class ident inherits parent using[T] { };
// struct ...
// union ...
struct ClassSignature
{
	struct ASTNode *ident;
	struct ASTNode *parent;
	struct ASTNode *type_names;
};

// enum ident  { }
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

struct Argument
{
	struct ASTNode *ident;
};

struct ArgumentList
{
	struct ASTNodeList items;
};

struct Parameter
{
	struct ASTNode *type;
	struct ASTNode *ident;
};

struct ParameterVariadic
{
	struct ASTNode *type;
	struct ASTNode *ident;
};

struct ParameterList
{
	struct ASTNodeList items;
};

struct Initializer
{
	struct ASTNode *value;
};

// .member = x
struct InitializerTag
{
	struct ASTNode *ident;
	struct ASTNode *value;
};

// AST node for a variable declaration, where 'some_var' is the variable being declared.
// ```
// int some_var := 5;
// ```
struct InitializerIndex
{
	struct ASTNode *index;
	struct ASTNode *value;
};

struct InitializerList
{
	struct ASTNodeList items;
};

// AST node for a geneeric argument, where 'obj' is the oject, and 'T' is the type.
// ```
// obj<int, ...>
// ```
struct GenericArgument
{
	struct ASTNode *type;
};

struct GenericArgumentList
{
	struct ASTNodeList items;
};

// Lambda capture
struct Capture
{
	enum CaptureKind
	{
		CAPTURE_REFERENCE,
		CAPTURE_VALUE,
	} kind;

	struct ASTNode *ident;
};

struct CaptureList
{
	struct ASTNodeList items;
};


struct Modifier {};
struct Qualifier {};
struct Designator {};
struct Field {};