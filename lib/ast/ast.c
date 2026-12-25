// ast.c - From "ast.h"

#include "ast/ast.h"
#include "support/bump_arena.h"
#include <assert.h>

extern bool ast_context_init(struct ASTContext *self, struct IdentifierTable *idents)
{
	assert(self != nullptr);

	self->idents = idents;

	self->root = nullptr;

	if (!bump_arena_init(&self->arena, 8000)) {
		LOG_ERROR("Error: could not initialize bump arena\n");
		return false;
	}

	return true;
}

extern void ast_context_free(struct ASTContext *self)
{
	assert(self != nullptr);

	self->root = nullptr;

	bump_arena_free(&self->arena);
}

extern void ast_node_print_tree(struct ASTNode *self, size_t depth)
{
	if (self == nullptr) {
		return;
	}

	if (depth > 0) {
		for (size_t i = 0; i < depth; ++i) {
			printf("  ");
		}
		printf("L ");
	}

	switch(self->kind)
	{
	case AST_NODE_DECL_COMPILATION_UNIT:
		printf("Decl AST Root\n");

		ast_node_list_print_items(&self->decl_compilation_unit.items, depth + 1);

		break;

	case AST_NODE_UNKNOWN:
		printf("Not an AST node\n");
		break;

	case AST_NODE_DECL_WITH_NAME:
		printf("Decl Name\n");
		break;

	case AST_NODE_DECL_MODULE:
		printf("Decl Module\n");

		ast_node_print_tree(self->decl_module.name, depth + 1);

		break;

	case AST_NODE_DECL_IMPORT:
	case AST_NODE_DECL_EXPORT:
	case AST_NODE_DECL_BLOCK:
	case AST_NODE_DECL_NAMESPACE:
	case AST_NODE_DECL_ANONYMOUS_NAMESPACE:
	case AST_NODE_DECL_FUNCTION:
	case AST_NODE_DECL_FUNCTION_PROTO:
	case AST_NODE_DECL_ENUM:
	case AST_NODE_DECL_ENUM_PROTO:
	case AST_NODE_DECL_CLASS:
	case AST_NODE_DECL_CLASS_PROTO:
	case AST_NODE_DECL_UNION:
	case AST_NODE_DECL_UNION_PROTO:
	case AST_NODE_DECL_CONSTRUCTOR:
	case AST_NODE_DECL_DESTRUCTOR:
	case AST_NODE_DECL_ANONYMOUS_DESTRUCTOR:
	case AST_NODE_DECL_VARIABLE:
	case AST_NODE_DECL_OPERATOR:
		//
	default:
		printf("Unknown node\n");
		break;
	}
}

extern void ast_node_list_print_items(struct ASTNodeList *self, size_t depth)
{
	FOR_EACH_PTR (struct ASTNode **, i, self) {
		ast_node_print_tree(*i, depth);
	}
}

extern struct ASTNode *ast_node_make_decl_compilation_unit(struct ASTContext *context, struct ASTNodeList *items)
{
	struct ASTNode *node = bump_arena_alloc(&context->arena, sizeof(struct ASTNode));
	node->kind = AST_NODE_DECL_COMPILATION_UNIT;

	node->decl_compilation_unit.items = *items;

	return node;
}

extern struct ASTNode *ast_node_make_decl_with_name(struct ASTContext *context, uint32_t ident)
{
	struct ASTNode *node = bump_arena_alloc(&context->arena, sizeof(struct ASTNode));
	node->kind = AST_NODE_DECL_WITH_NAME;

	node->decl_with_name.ident = ident;

	return node;
}

extern struct ASTNode *ast_node_make_decl_module(struct ASTContext *context, struct ASTNode *name)
{
	struct ASTNode *node = bump_arena_alloc(&context->arena, sizeof(struct ASTNode));
	node->kind = AST_NODE_DECL_MODULE;

	node->decl_module.name = name;

	return node;
}

[[maybe_unused]] extern struct ASTNode *ast_node_make(struct ASTContext *context, enum ASTNodeKind kind)
{
	struct ASTNode *node = bump_arena_alloc(&context->arena, sizeof(struct ASTNode));

	node->kind = kind;

	return node;
}

extern struct ASTNodeList ast_node_list_make(struct ASTContext *context, struct ASTNodeBuffer *buffer)
{
	struct ASTNodeList self = {
		self.ptr = bump_arena_alloc(&context->arena, sizeof(struct ASTNode *) * buffer->length),
		self.length = buffer->length,
	};

	memcpy(self.ptr, buffer->ptr, sizeof(struct ASTNode *) * buffer->length);

	return self;
}