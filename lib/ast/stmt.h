// stmt.h - AST nodes for statements

#pragma once

#include "ast/ast_internal.h"

struct ASTNode;

struct StmtBlock
{
	struct ASTNodeList items;
};

struct StmtDecl
{
	struct ASTNode *decl;
};

struct StmtExpr
{
	struct ASTNode *expr;
};

struct StmtDelete
{
	struct ASTNode *expr;
};

struct StmtIf
{
	struct ASTNode *cond;
	struct ASTNode *body;
	struct ASTNode *next;
};

struct StmtElif
{
	struct ASTNode *cond;
	struct ASTNode *body;
	struct ASTNode *next;
};

struct StmtElse
{
	struct ASTNode *body;
};

struct StmtWhile
{
	struct ASTNode *cond;
	struct ASTNode *body;
};

struct StmtDoWhile
{
	struct ASTNode *cond;
	struct ASTNode *body;
};

struct StmtFor
{
	struct ASTNode *left;
	struct ASTNode *middle;
	struct ASTNode *right;
	struct ASTNode *body;
};

struct StmtVariadicFor
{
	struct ASTNodeList *clauses;
	struct ASTNode *body;
};

struct StmtForIn
{
	struct ASTNode *type;
	struct ASTNode *ident;
	struct ASTNode *expr;
	struct ASTNode *body;
};

struct StmtSwitch
{
	struct ASTNode *ident;
	struct ASTNodeList cases;
};

struct StmtSwitchCase
{
	struct ASTNode *cond;
	struct ASTNode *body;
};

struct StmtSwitchDefault
{
	struct ASTNode *body;
};

struct StmtBuiltinConditional
{
	enum StmtBuiltinConditionalKind
	{
		STMT_BUILT_IN_CONDTIONAL_TRY,
		STMT_BUILT_IN_CONDTIONAL_EXCEPT,
		STMT_BUILT_IN_CONDTIONAL_RECOVER,
		STMT_BUILT_IN_CONDTIONAL_BREAK,
	} kind;

	struct ASTNode *header;
	struct ASTNode *body;
};

struct StmtTry
{
	struct ASTNode *try_clause;
	struct ASTNode *except_clause;
	struct ASTNode *recover_clause;
	struct ASTNode *fail_body;
};

struct StmtLoop
{
	struct ASTNodeList sections;
	struct ASTNode *body;
};

struct StmtReturn
{
	struct ASTNode *expr;
};

struct StmtBreak
{
	// 
};

struct StmtContinue
{
	// 
};

struct StmtGoto
{
	struct ASTNode *ident;
};

struct StmtLabel
{
	struct ASTNode *ident;
};

struct StmtAddressLabel
{
	struct ASTNode *ident;
};

struct StmtNamedSection
{
	struct ASTNode *ident;
	struct ASTNode *body;
};

struct StmtBuiltInSection
{
	enum StmtBuiltInSectionKind
	{
		STMT_BUILT_IN_SECTION_BEFORE,
		STMT_BUILT_IN_SECTION_DURING,
		STMT_BUILT_IN_SECTION_THEN,
		STMT_BUILT_IN_SECTION_AFTER,
		STMT_BUILT_IN_SECTION_CASE,
		STMT_BUILT_IN_SECTION_DEFAULT,
		STMT_BUILT_IN_SECTION_PUBLIC,
		STMT_BUILT_IN_SECTION_PRIVATE,
		STMT_BUILT_IN_SECTION_PROTECTED,
		STMT_BUILT_IN_SECTION_CUSTOM,
	} kind;

	struct ASTNode *ident;
	struct ASTNode *body;
};

struct StmtAssert
{
	struct ASTNode *expr;
};

struct StmtAssertMessage
{
	struct ASTNode *expr;
	struct ASTNode *message;
};

struct StmtStaticAssert
{
	struct ASTNode *expr;
};

struct StmtStaticAssertMessage
{
	struct ASTNode *expr;
	struct ASTNode *message;
};

struct StmtAssume
{
	struct ASTNode *expr;
};