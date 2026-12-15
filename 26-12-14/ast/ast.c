// ast.c - From "ast.h"

#include "ast/ast.h"
#include "support/bump_arena.h"

extern bool ast_context_init(struct ASTContext *self)
{
	self->root = nullptr;

	if (!bump_arena_init(&self->arena, 8000)) {
		fprintf(stderr, "Error: could not initialize bump arena\n");
		goto failure;
	}

	return true;

failure:

	ast_context_free(self);

	return false;
}

extern void ast_context_free(struct ASTContext *self)
{
	ASSERT(self != nullptr);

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
	case AST_NODE_PROGRAM:
		printf("Program\n");

		ast_node_list_print_items(&self->program.items, depth + 1);

		break;
	case AST_NODE_IDENTIFIER:
		break;
	default:
		printf("Unknown node\n");
		break;
	}
}

extern void ast_node_list_print_items(struct ASTNodeList *self, size_t depth)
{
	ARRAY_FOR_EACH_PTR (struct ASTNode **, i, self) {
		ast_node_print_tree(*i, depth);
	}
}

extern struct ASTNode *ast_node_make_program(struct ASTContext *context, struct ASTNodeList *items)
{
	struct ASTNode *node = bump_arena_alloc(&context->arena, sizeof(struct ASTNode));
	node->kind = AST_NODE_PROGRAM;

	node->program.items = *items;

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