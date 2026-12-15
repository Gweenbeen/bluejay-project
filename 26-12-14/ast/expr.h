// expr.h - AST nodes for expressions

#pragma once

#include "ast/ast_internal.h"
#include "token/token.h"
#include "support/common.h"

struct ASTNode;

// contains uint, uint8, uint16, uint32, uint64, int, int8, int16, int32, int64
struct ExprLiteralInteger
{
	struct StringView loc;
};

// contains float32, float64
struct ExprLiteralFloat
{
	struct StringView loc;
};

// containst char
struct ExprLiteralChar
{
	struct StringView loc;
};

// contains true, false
struct ExprLiteralBoolean
{
	enum TokenKind kind;
};

// contains string, cstring, pstring
struct ExprLiteralString
{
	enum ExprLiteralStringKind
	{
		EXPR_LITERAL_STRING_UTF8,
		EXPR_LITERAL_STRING_UTF16,
		EXPR_LITERAL_STRING_UTF32,
	} kind;
	struct StringView loc;
};

struct ExprLiteralBuiltin
{
	enum ExprLiteralBuiltinKind
	{
		EXPR_LITERAL_BUILTIN_NULL,
		EXPR_LITERAL_BUILTIN_NIL,
		EXPR_LITERAL_BUILTIN_UNSAFE,
	} kind;
};

struct ExprIdentifer
{
	struct StringView loc;
};

// AST node for a prefix unary expression, where 'a' is the operand
// ```
// +a
// ```
struct ExprUnaryPrefix
{
	struct ASTNode *operand;
	enum TokenKind op;
};

// AST node for a prefix unary expression, where 'a' is the operand
// ```
// a++
// ```
struct ExprUnaryPostfix
{
	struct ASTNode *operand;
	enum TokenKind op;
};

// AST node for a binary expression, where 'a' and 'b' are left and right operands.
// ```
// (a) + (b)
// ```
struct ExprBinary
{
	struct ASTNode *left;
	struct ASTNode *right;
	enum TokenKind op;
};

// AST node for a binary expression, where 'a' is the condition, and 'x' and 'y' are the resulting operands.
// ```
// (a) ? (x) : (y)
// ```
struct ExprTernary
{
	struct ASTNode *cond;
	struct ASTNode *then_stmt;
	struct ASTNode *else_stmt;
};

// AST node for a binary expression, where 'a' is assigned value 'b'
// ```
// a = b
// ```
struct ExprAssign
{
	struct ASTNode *ident;
	struct ASTNode *expr;
	enum TokenKind op;
};

// AST node for a binary expression, where function 'a' is called with parameter 'x'.
// ```
// a(x);
// ```
struct ExprFunctionCall
{
	struct ASTNode *callee;
	struct ASTNode *arguments;
};

// AST node for a binary expression, where function 'a' is called with parameter 'x'.
// ```
// a(x);
// ```
struct ExprMember
{
	enum ExprMemberKind
	{
		// foo.bar
		EXPR_MEMBER_DOT,

		// foo->bar
		EXPR_MEMBER_POINTER,

		// Foo::foo
		EXPR_MEMBER_SCOPE,

		// foo:default
		EXPR_MEMBER_name,
	} kind;

	struct ASTNode *ident;
	struct ASTNode *member;
};

struct ExprPointerMember
{
	struct ASTNode *ident;
	struct ASTNode *member;
};

struct ExprNamespaceMember
{
	struct ASTNode *ident;
	struct ASTNode *member;
};

// AST node for a binary expression.
//
// Where array 'a' is at position 'x'.
// ```
// a[x];
// ```
struct ExprIndex
{
	struct ASTNode *ident;
	struct ASTNode *index;
};

// AST node for a type cast.
//
// Where variable 'a' is casted to type 'T'.
// ```
// (T)a;
// ```
struct ExprCast
{
	enum ExprCastKind
	{
		// Type cast using default syntax.
		EXPR_CAST_USING_DEFAULT,

		// Type cast using 'static_cast' keyword.
		//
		// Where variable 'a' is casted to type 'T'.
		// ```
		// static_cast<T>(a);
		// ```
		EXPR_CAST_USING_STATIC_CAST,
	} kind;

	struct ASTNode *type;
	struct ASTNode *ident;
};

struct ExprLambda
{
	struct ASTNode *signature;
	struct ASTNode *capture;
	struct ASTNode *body;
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

// AST node for move expression
//
// ```
// move(x, y);
// ```
struct ExprMove
{
	struct ASTNode *expr;
};

struct ExprCopy
{
	struct ASTNode *expr;
};

struct ExprDelete
{
	struct ASTNode *expr;
};

struct ExprFormatString
{
	struct ASTNode *expr;
};