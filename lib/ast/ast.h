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

struct IdentifierTable;
struct TokenCursor;

// ASTNode :: AST node to be used for parsing
struct ASTNode
{
	uint32_t source_loc;

	enum ASTNodeKind
	{
		AST_NODE_DECL_AST_ROOT,
		AST_NODE_DECL_NAME,
		AST_NODE_DECL_MODULE,
		AST_NODE_DECL_IMPORT,
		AST_NODE_DECL_EXPORT,
		AST_NODE_DECL_BLOCK,
		AST_NODE_DECL_NAMESPACE,
		AST_NODE_DECL_ANONYMOUS_NAMESPACE,
		AST_NODE_DECL_FUNCTION,
		AST_NODE_DECL_FUNCTION_PROTO,
		AST_NODE_DECL_ENUM,
		AST_NODE_DECL_ENUM_PROTO,
		AST_NODE_DECL_CLASS,
		AST_NODE_DECL_CLASS_PROTO,
		AST_NODE_DECL_UNION,
		AST_NODE_DECL_UNION_PROTO,
		AST_NODE_DECL_CONSTRUCTOR,
		AST_NODE_DECL_DESTRUCTOR,
		AST_NODE_DECL_ANONYMOUS_DESTRUCTOR,
		AST_NODE_DECL_VARIABLE,
		AST_NODE_DECL_OPERATOR,

		AST_NODE_UNKNOWN,
	} kind;

	union
	{
		struct DeclASTRoot decl_ast_root;
		struct DeclName decl_name;
		struct DeclModule decl_module;
		struct DeclImport decl_import;
		struct DeclExport decl_export;
		struct DeclBlock decl_block;
		struct DeclNamespace decl_namespace;
		struct DeclAnonymousNamespace decl_anonymous_namespace;
		struct DeclFunction decl_function;
		struct DeclFunctionProto decl_function_proto;
		struct DeclEnum decl_enum;
		struct DeclEnumProto decl_enum_proto;
		struct DeclClass decl_class;
		struct DeclClassProto decl_class_proto;
		struct DeclUnion decl_union;
		struct DeclUnionProto decl_union_proto;
		struct DeclConstructor decl_constructor;
		struct DeclDestructor decl_destructor;
		struct DeclAnonymousDestructor decl_anonymous_destructor;
		struct DeclVariable decl_variable;
		struct DeclOperator decl_operator;
	};
};

// ASTContext :: Contains AST
struct ASTContext
{
	struct IdentifierTable *idents;

	struct ASTNode *root;

	struct BumpArena arena;
};

// ASTNodeBuffer :: Temporary array of ASTNode
struct ASTNodeBuffer
{
	ARRAY_DEFINE_HEADER(struct ASTNode *);
};
ARRAY_DEFINE_IMPL(struct ASTNodeBuffer, ast_node_buffer, struct ASTNode *);

extern bool ast_context_init(struct ASTContext *self, struct IdentifierTable *idents);
extern void ast_context_free(struct ASTContext *self);
extern void ast_node_print_tree(struct ASTNode *self, size_t depth);
extern void ast_node_list_print_items(struct ASTNodeList *self, size_t depth);
extern struct ASTNode *ast_node_make_decl_ast_root(struct ASTContext *context, struct ASTNodeList *items);
extern struct ASTNode *ast_node_make_decl_name(struct ASTContext *context, uint32_t ident);
extern struct ASTNode *ast_node_make_decl_module(struct ASTContext *context, struct ASTNode *ident);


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