// decl.h - AST nodes for declarations

#pragma once

#include "ast/ast_internal.h"
#include "driver/token_kinds.h"
#include <stdint.h>

struct ASTNode;

  

// Root node
struct DeclCompilationUnit
{
	struct ASTNodeList items;
};

// Declaration containing an identifiers, i.e function, variable, class
struct DeclWithName
{
	struct ASTNode *decl;
	uint32_t ident;
};

// Declaration of an identifier, i.e variable name, enum constant
struct DeclOrExprReference
{
	uint32_t ident;
};

// Declaration with a qualifier
// extern export
// const func
struct DeclQualified
{
	struct ASTNode *type;
	struct ASTNode *decl;
};

// Paramater declared with an identifier
struct DeclParameter
{
	struct ASTNode *type;
	struct ASTNode *ident;
};

// Parameter declared without an identifier
struct DeclParameterImplicit
{
	struct ASTNode *type;
};

struct DeclParameterList
{
	struct ASTNodeList items;
};

// AST node for a module declaration.
// module y;
struct DeclModule
{
	struct ASTNode *name;
};

// import y;
// import a.b.c;
struct DeclImport
{
	struct ASTNode *symbol;
};

// export func
// export y
struct DeclExport
{
	struct ASTNode *decl;
};


// {}
struct DeclBlock
{
	struct ASTNodeList items;
};

// namespace T {}
struct DeclNamespace
{
	struct ASTNode *ident;
	struct ASTNodeList items;
};

// namespace {}
struct DeclImplicitNamespace
{
	struct ASTNodeList items;
};


// func a() -> T {}
struct DeclFunction
{
	struct ASTNode *ident;
	struct ASTNode *signature;
	struct ASTNode *body;
};

struct DeclFunctionProto
{
	struct ASTNode *ident;
	struct ASTNode *signature;
};

// construct () {}
struct DeclFunctionConstructor
{
	struct ASTNode *ident;
	struct ASTNode *parameters;
	struct ASTNode *body;
};

// destruct () {}
struct DeclFunctionDestructor
{
	struct ASTNode *ident;
	struct ASTNode *parameters;
	struct ASTNode *body;
};



// Enumerator declaration
struct DeclEnum
{
	struct ASTNode *signature;
	struct ASTNode *body;
};

struct DeclEnumProto
{
	struct ASTNode *ident;
};

// Class declaration
struct DeclClass
{
	struct ASTNode *signature;
	struct ASTNode *body;
};

struct DeclAccessSpecifier
{
	struct ASTNode *ident;
	struct ASTNode *body;
};


struct DeclClassProto
{
	struct ASTNode *ident;
};

// Union declaration
struct DeclUnion
{
	struct ASTNode *ident;
	struct ASTNode *body;
};

struct DeclUnionProto
{
	struct ASTNode *ident;
};

// Variable declaration
struct DeclVariable
{
	enum DeclVariableKind
	{
		// Variable initialized with a value
		DECL_VARIABLE_EXPLICIT,

		// Variable initialized without a value
		DECL_VARIABLE_IMPLICIT,

		// Variable initialized as an object
		DECL_VARIABLE_BRACED,
	} kind;

	struct ASTNode *type;
	struct ASTNode *ident;
	struct ASTNode *value;
};

// Operator declaration
struct DeclOperator
{
	enum DeclOperatorKind
	{
		DECL_OPERATOR_FUNCTION,
		DECL_OPEARTOR_VARIABLE,
		DECL_OPERATOR_ANONYMOUS,
	} kind;
	
	struct ASTNode *function;
	enum TokenKind op;
};

struct DeclAssert
{
	struct ASTNode *expr;
	struct ASTNode *message;
};

struct DeclStaticAssert
{
	struct ASTNode *expr;
	struct ASTNode *message;
};

struct DeclAssume
{
	struct ASTNode *expr;
};

// Code region specifier
// before:
struct DeclRegionSpecifier
{
	struct ASTNode *ident;
	struct ASTNode *body;
};

struct DeclLabel
{
	struct ASTNode *ident;
};