// decl.h - AST nodes for declarations

#pragma once

#include "ast/ast_internal.h"
#include "driver/token_kinds.h"
#include <stdint.h>

struct ASTNode;

// AST node wrapping the root node of an 'ASTContext'.
struct DeclASTRoot
{
	struct ASTNodeList items;
};

// AST node wrapping an identifier.
struct DeclName
{
	uint32_t ident;
};

// AST node for a module declaration.
// Where 'x' is the name of the module
//
// ```
// module x;
// ```
struct DeclModule
{
	struct ASTNode *ident;
};

// AST node for an import declaration.
// Where 'x' is the name of the module being imported
//
// ```
// import x;
// ```
struct DeclImport
{
	struct ASTNode *path;
};

// AST node for an export declaration.
// Where 'x' is the symbol being exported
// ```
// export x;
// ```
struct DeclExport
{
	enum DeclExportKind
	{
		DECL_EXPORT_DECLARATION,
		DECL_EXPORT_PATH,
	} kind;

	struct ASTNode *stmt;
};

// AST node for an anonymous block declaration.
//
// ```
// {
//      ...
// }
// ```
struct DeclBlock
{
	struct ASTNodeList items;
};

struct DeclNamespace
{
	struct ASTNode *ident;
	struct ASTNodeList items;
};

struct DeclAnonymousNamespace
{
	struct ASTNodeList items;
};

// AST node for a function definition declaration.
// Where 'some_func' is the function being declared and defined
//
// ```
// func some_func() -> void
// {
//     ...
// }
// ```
struct DeclFunction
{
	struct ASTNode *ident;
	struct ASTNode *signature;
	struct ASTNode *body;
};

// AST node for a function prototype declaration.
// Where 'some_func' is the function being declared but not defined
//
// ```
// func some_func() -> void;
// ```
struct DeclFunctionProto
{
	struct ASTNode *ident;
	struct ASTNode *signature;
};

// AST node for an enum definition declaration.
// Where 'SomeEnum' is the enum being declared and defined
//
// ```
// enum SomeEnum
// {
//     ...
// };
// ```
struct DeclEnum
{
	struct ASTNode *signature;
	struct ASTNode *body;
};

// AST node for an enum prototype declaration.
// Where 'SomeEnum' is the enum being declared but not defined.
//
// ```
// enum SomeEnum;
// ```
struct DeclEnumProto
{
	struct ASTNode *ident;
};

// AST node for a class definition declaration, where 'SomeClass' is the class being declared and defined.
//
// ```
// class SomeClass
// {
//     ...
// };
// ```
struct DeclClass
{
	struct ASTNode *signature;
	struct ASTNode *body;
};

// AST node for a class prototype declaration, where 'SomeClass' is the class being declared but not defined.
//
// ```
// class SomeClass;
// ```
struct DeclClassProto
{
	struct ASTNode *ident;
};

struct DeclUnion
{
	struct ASTNode *ident;
	struct ASTNode *body;
};

struct DeclUnionProto
{
	struct ASTNode *ident;
};

struct DeclConstructor
{
	struct ASTNode *ident;
	struct ASTNode *parameters;
	struct ASTNode *body;
};

struct DeclDestructor
{
	struct ASTNode *ident;
	struct ASTNode *parameters;
	struct ASTNode *body;
};

struct DeclAnonymousDestructor
{
	struct ASTNode *parameters;
	struct ASTNode *body;
};

// AST node for a variable declaration, where 'some_var' is the variable being declared.
// ```
// int some_var := 5;
// ```
struct DeclVariable
{
	enum DeclVariableKind
	{
		// Variable initialized with a value
		//
		// Where 'foo' is the variable being declared
		// ```
		// int foo;
		// ```
		DECL_VARIABLE_IMPLICIT,

		// Variable initialized without a value
		//
		// Where 'foo' is the variable being declared, and 'x' is the value
		// ```
		// int foo := x;
		// ```
		DECL_VARIABLE_EXPLICIT,

		// Variable initialized as an object
		//
		// Where 'Obj' is the class, and 'obj' is the object being declared
		// ```
		// class Obj obj{};
		// ```
		DECL_VARIABLE_BRACED,

		// Variable initialized as 'unsafe'
		//
		// Where 'foo' is the variable
		// ```
		// int foo := unsafe;
		// ```
		DECL_VARIABLE_UNSAFE,
	} kind;

	struct ASTNode *type;
	struct ASTNode *ident;
	struct ASTNode *value;
};

// AST node for operator declaration
//
// ```
// operator reserve(size) -> address* { ... }
// ```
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