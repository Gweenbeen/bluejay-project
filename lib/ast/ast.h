// ast.h - AST nodes

#pragma once

#include "ast/ast_internal.h"
#include "ast/auxiliary.h"
#include "ast/decl.h"
#include "ast/expr.h"
#include "ast/stmt.h"
#include "ast/type.h"
#include "support/bump_arena.h"
#include "support/array.h"
#include <string.h>

// ASTNode :: AST node to be used for parsing
struct ASTNode
{
	enum ASTNodeKind 
	{
		AST_NODE_PROGRAM,
		AST_NODE_IDENTIFIER,
		// put other definitions here

		// Either an ASTNode that doesn't have a specific kind, or an ASTNode that doesn't have a value.
		AST_NODE_UNKNOWN,

		// Sentinel value
		AST_NODE_END,
	} kind;

	union
	{
		struct Program program;
		struct Identifier identifier;
		//
	};
};

// ASTContext :: Contains AST
struct ASTContext
{
	struct BumpArena arena;

	struct ASTNode *root;
};

// ASTNodeBuffer :: Temporary array of ASTNode
struct ASTNodeBuffer
{
	DEFINE_ARRAY_HEADER(struct ASTNode *);
};
DEFINE_ARRAY_IMPL(struct ASTNodeBuffer, ast_node_buffer, struct ASTNode *);

extern bool ast_context_init(struct ASTContext *self);
extern void ast_context_free(struct ASTContext *self);
extern void ast_node_print_tree(struct ASTNode *self, size_t depth);
extern void ast_node_list_print_items(struct ASTNodeList *self, size_t depth);
extern struct ASTNode *ast_node_make_program(struct ASTContext *context, struct ASTNodeList *items);
extern struct ASTNode *ast_node_make_identifier(struct ASTContext *context);

/*
extern struct ASTNode *ast_node_make_path(struct ASTContext *context);
extern struct ASTNode *ast_node_make_function_signature(struct ASTContext *context);
extern struct ASTNode *ast_node_make_class_signature(struct ASTContext *context);
extern struct ASTNode *ast_node_make_enum_signature(struct ASTContext *context);
extern struct ASTNode *ast_node_make_argument(struct ASTContext *context);
extern struct ASTNode *ast_node_make_argument_list(struct ASTContext *context);
extern struct ASTNode *ast_node_make_parameter(struct ASTContext *context);
extern struct ASTNode *ast_node_make_parameter_list(struct ASTContext *context);
extern struct ASTNode *ast_node_make_initializer(struct ASTContext *context);
extern struct ASTNode *ast_node_make_initializer_tag(struct ASTContext *context);
extern struct ASTNode *ast_node_make_initializer_index(struct ASTContext *context);
extern struct ASTNode *ast_node_make_initializer_list(struct ASTContext *context);
extern struct ASTNode *ast_node_make_generic_argument(struct ASTContext *context);
extern struct ASTNode *ast_node_make_generic_argument_list(struct ASTContext *context);
extern struct ASTNode *ast_node_make_modifier(struct ASTContext *context);
extern struct ASTNode *ast_node_make_qualifier(struct ASTContext *context);
extern struct ASTNode *ast_node_make_designator(struct ASTContext *context);
extern struct ASTNode *ast_node_make_field(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_module(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_import(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_export(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_block(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_function(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_function_proto(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_enum(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_enum_proto(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_class(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_class_proto(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_union(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_union_proto(struct ASTContext *context);
extern struct ASTNode *ast_node_make_decl_variable(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_literal_integer(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_literal_float(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_literal_char(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_literal_boolean(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_literal_string(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_identifer(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_unary(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_binary(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_ternary(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_assign(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_function_call(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_member(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_pointer_member(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_namespace_member(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_index(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_cast(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_nil(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_sizeof(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_typeof(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_length(struct ASTContext *context);
extern struct ASTNode *ast_node_make_expr_reserve(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_block(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_decl(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_expr(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_delete(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_if(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_elif(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_else(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_while(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_do_while(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_for(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_for_in(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_try(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_loop(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_return(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_break(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_continue(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_goto(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_indirect_goto(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_label(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_builtin_label(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_assert(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_assert_message(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_static_assert(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_static_assert_message(struct ASTContext *context);
extern struct ASTNode *ast_node_make_stmt_assume(struct ASTContext *context);
extern struct ASTNode *ast_node_make_type_builtin(struct ASTContext *context);
extern struct ASTNode *ast_node_make_type_user_defined(struct ASTContext *context);
extern struct ASTNode *ast_node_make_type_array(struct ASTContext *context);
extern struct ASTNode *ast_node_make_type_pointer(struct ASTContext *context);
extern struct ASTNode *ast_node_make_type_reference(struct ASTContext *context);
extern struct ASTNode *ast_node_make_type_function(struct ASTContext *context);
extern struct ASTNode *ast_node_make_type_function_proto(struct ASTContext *context);
*/
[[maybe_unused]] extern struct ASTNode *ast_node_make(struct ASTContext *context, enum ASTNodeKind kind);
extern struct ASTNodeList ast_node_list_make(struct ASTContext *context, struct ASTNodeBuffer *buffer);

// static struct ASTNodeList ast_node_list_make(struct ASTNodeBuffer *buffer, struct BumpArena *arena)
// {
	// ARRAY_FOR_EACH (struct ASTNode **, i, nodes) {
		// printf("node! %d ", (*i)->number);
	// }
	// struct ASTNodeList self = {
		// .ptr = bump_arena_alloc(arena, sizeof(struct ASTNode) * buffer->length),
		// .length = buffer->length,
	// };
// 
	// memcpy(self.ptr, buffer->ptr, sizeof(struct ASTNode) * buffer->length);
// 
	// return self;
// }