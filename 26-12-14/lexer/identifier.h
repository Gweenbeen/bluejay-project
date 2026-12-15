// identifier.h

#pragma once

struct Identifier
{
	enum IdentifierKind
	{
		IDENTIFIER_KEYWORD,
	} kind;

	struct StringView string;
};

struct IdentifierTable
{
	struct String string;
	struct HashMap offsets;
};

extern void identifier_table_init(struct IdentifierTable *self);
extern void identifier_table_free(struct IdentifierTable *self);
extern void identifier_table_register(struct IdentifierTable *self, const char *key);
extern void identifier_table_add_keywords();
extern void identifier_table_find();