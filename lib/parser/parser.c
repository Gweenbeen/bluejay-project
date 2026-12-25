// Copyright (c) 2026 Justin Wallace
// parser.c - From parser.h

#include "parser.h"
#include "ast/ast.h"
#include "driver/token_kinds.h"
#include <assert.h>

static struct ASTNode *parse_decl_compilation_unit(struct Parser *self);
static struct ASTNode *parse_basic(struct Parser *self);
static struct ASTNode *parse_module(struct Parser *self);


extern bool parser_run(
	struct ASTContext *ast,
	struct TokenStream *tokens)
{
	struct Parser self = {
		.ast = ast,
		.cursor = token_stream_cursor_make(tokens),
	};

	struct ASTNode *root = parse_decl_compilation_unit(&self);

	self.ast->root = root;

	return true;
}

static struct ASTNode *parse_decl_compilation_unit(struct Parser *self)
{
	struct ASTNodeBuffer buf = {0};
	ast_node_buffer_init(&buf, 4);

	while (!token_stream_cursor_is(&self->cursor, TOKEN_EOF))
	{
		struct ASTNode *node = parse_basic(self);

		ast_node_buffer_push_back(&buf, node);
	}

	struct ASTNodeList list = ast_node_list_make(self->ast, &buf);

	ast_node_buffer_free(&buf);

	return ast_node_make_decl_compilation_unit(self->ast, &list);
}

static struct ASTNode *parse_basic(struct Parser *self)
{
	if (token_stream_cursor_is(&self->cursor, TOKEN_KW_MODULE))
	{
		token_stream_cursor_advance(&self->cursor);

		return parse_module(self);
	}

	token_stream_cursor_advance(&self->cursor);

	return ast_node_make(self->ast, AST_NODE_UNKNOWN);
}

static struct ASTNode *parse_module(struct Parser *self)
{
	if (!token_stream_cursor_is(&self->cursor, TOKEN_IDENTIFIER)) {
		return ast_node_make(self->ast, AST_NODE_UNKNOWN);
	}

	token_stream_cursor_advance(&self->cursor);

	struct ASTNode *ident = ast_node_make_decl_with_name(self->ast, token_stream_cursor_ptr(&self->cursor)->string_id);

	if (!token_stream_cursor_expect(&self->cursor, TOKEN_KW_SEMICOLON)) {
		return ast_node_make(self->ast, AST_NODE_UNKNOWN);
	}

	return ast_node_make_decl_module(self->ast, ident);
}