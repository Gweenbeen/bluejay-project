// expr.h - AST nodes for expressions

#pragma once

#include "ast/ast_internal.h"
#include "driver/token_kinds.h"
#include "support/common.h"

struct ASTNode;

struct ExprConstant
{
	uint32_t name;
};

struct ExprLabel
{
	struct ASTNode *ident;
};

struct ExprAddressLabel
{
	struct ASTNode *ident;
};

// +a
struct ExprUnaryPrefix
{
	struct ASTNode *operand;
	enum TokenKind op;
};

// a+
struct ExprUnaryPostfix
{
	struct ASTNode *operand;
	enum TokenKind op;
};

// a + b
struct ExprBinary
{
	struct ASTNode *left;
	struct ASTNode *right;
	enum TokenKind op;
};

// a ? x : y
struct ExprTernary
{
	struct ASTNode *cond;
	struct ASTNode *then_stmt;
	struct ASTNode *else_stmt;
};

// a = b
struct ExprAssign
{
	struct ASTNode *target;
	struct ASTNode *expr;
	enum TokenKind op;
};

struct ExprArgument
{
	struct ASTNode *ident;
};

struct ExprArgumentList
{
	struct ASTNodeList items;
};

// x(y)
struct ExprFunctionCall
{
	struct ASTNode *callee;
	struct ASTNode *arguments;
};

// "string"
struct ExprInitializerStringLiteral
{
	struct ASTNode *value;
};

// .y = x
struct ExprInitializerDesignated
{
	struct ASTNode *ident;
	struct ASTNode *value;
};

// [y] = x
struct ExprInitializerIndex
{
	struct ASTNode *index;
	struct ASTNode *value;
};

struct ExprInitializerList
{
	struct ASTNodeList items;
};

// a.b
struct ExprMemberValue
{
	// enum ExprMemberKind
	// {
	// 	// foo.bar
	// 	EXPR_MEMBER_DOT,

	// 	// foo->bar
	// 	EXPR_MEMBER_POINTER,

	// 	// Foo::foo
	// 	EXPR_MEMBER_SCOPE,
	// } kind;

	struct ASTNode *base;
	struct ASTNode *member;
};

// x->y
struct ExprMemberReference
{
	struct ASTNode *base;
	struct ASTNode *member;
};

// x::y
struct ExprMemberNamespace
{
	struct ASTNode *base;
	struct ASTNode *member;
};

// a[y]
struct ExprArrayIndex
{
	struct ASTNode *base;
	struct ASTNode *index;
};

// (T)a
struct ExprCast
{
	enum ExprCastKind
	{
		// Type cast using default syntax.
		EXPR_CAST_USING_DEFAULT,

		// static_cast
		EXPR_CAST_USING_STATIC_CAST,
	} kind;

	struct ASTNode *type;
	struct ASTNode *operand;
};

struct ExprLambda
{
	struct ASTNode *signature;
	struct ASTNode *capture;
	struct ASTNode *body;
};

// &{}
struct ExprBlockClosure
{
	struct ASTNodeList items;
};

struct ExprSizeof
{
	struct ASTNode *ident;
};

struct ExprTypeof
{
	struct ASTNode *ident;
};

struct ExprLength
{
	struct ASTNode *ident;
};

struct ExprReserve
{
	struct ASTNode *expr;
};

struct ExprCopy
{
	struct ASTNode *expr;
};

struct ExprMove
{
	struct ASTNode *expr;
};