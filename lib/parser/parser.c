// parser.c

#include "token/token.h"
#include "parser/parser.h"
#include "ast/ast.h"
#include "ast/ast_internal.h"

static struct ASTNode *parse_program(struct Parser *parser);
static struct ASTNode *parse_identifier(struct Parser *parser);
static struct ASTNode *parse_builtin_label(struct Parser *parser);
static struct ASTNode *parse_parameter(struct Parser *parser);
static struct ASTNode *parse_parameter_list(struct Parser *parser);
static struct ASTNode *parse_argument(struct Parser *parser);
static struct ASTNode *parse_argument_list(struct Parser *parser);
static struct ASTNode *parse_initializer(struct Parser *parser);
static struct ASTNode *parse_initializer_list(struct Parser *parser);
static struct ASTNode *parse_modifier(struct Parser *parser);

static struct ASTNode *parse_module(struct Parser *parser);
static struct ASTNode *parse_block(struct Parser *parser);
static struct ASTNode *parse_function(struct Parser *parser);
static struct ASTNode *parse_enum(struct Parser *parser);
static struct ASTNode *parse_class(struct Parser *parser);
static struct ASTNode *parse_union(struct Parser *parser);
static struct ASTNode *parse_variable(struct Parser *parser);

static struct ASTNode *parse_expression(struct Parser *parser);
static struct ASTNode *parse_expression_using_binding_power(struct Parser* parser, int min_power);
static int binding_power_of(enum TokenKind kind);
static bool is_binary_operator(enum TokenKind kind);

static struct ASTNode *parse_if(struct Parser *parser);
static struct ASTNode *parse_while(struct Parser *parser);
static struct ASTNode *parse_for(struct Parser *parser);
static struct ASTNode *parse_loop(struct Parser *parser);
static struct ASTNode *parse_try(struct Parser *parser);
static struct ASTNode *parse_jump(struct Parser *parser);
static struct ASTNode *parse_operator(struct Parser *parser);

static struct ASTNode *parse_type_primary(struct Parser *parser);
static struct ASTNode *parse_type_prefix(struct Parser *parser);
static struct ASTNode *parse_type_postfix(struct Parser *parser);
static struct ASTNode *parse_type_program(struct Parser *parser);

extern void parser_run(struct ASTContext *ast, struct ScopeContext *scope, struct TokenStream *tokens)
{
	struct Parser self = {0};

	self.ast = ast;
	self.scope = scope;
	self.tokens = tokens;

	self.ast->root = parse_program(&self);
}

static struct ASTNode *parse_program(struct Parser *parser)
{
	struct ASTNodeBuffer items = {0};
	ast_node_buffer_init(&items);

	printf("generating ast\n");

	while (token_stream_current(parser->tokens)->kind != TOKEN_EOF ) {
		ast_node_buffer_push_back(&items, ast_node_make(parser->ast, AST_NODE_UNKNOWN));

		// token_print(token_stream_current(parser->tokens));
		token_stream_advance(parser->tokens);
	}

	struct ASTNodeList nodes = ast_node_list_make(parser->ast, &items);

	ast_node_buffer_free(&items);

	return ast_node_make_program(parser->ast, &nodes);
}