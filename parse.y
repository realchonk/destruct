%{
#include <stdlib.h>
#include "ast.h"

int yylex (void);
void yyerror (const char *, ...);
%}

%token IDENT, INT
%token SIZEOF, STRUCT, UNION, CONST, IF, EQ
%token I8, I16, I32, I64, U8, U16, U32, U64

%union {
	struct structure *st;
	struct value *val;
	struct uitem *ui;
	struct item *it;
	struct type *ty;
	struct cond *co;
	char *s;
	int i;

	struct {
		void **ptr;
		size_t len, cap;
	} list;
};

%%

file		: file struct ';'			{ list_push (&$$, &$1, $2.st); }
      		| struct ';'				{ list_new_with (&$$, $1.st); }
		;

struct		: STRUCT ident '{' items comma '}' 	{ structure (&$$, $2.s, &$4); }
		;

ident		: IDENT					{ $$.s = $1.s; }
       		|					{ $$.s = NULL; }
		;

comma		: ',' | ;

items		: items ',' item			{ list_push (&$$, &$1, $3.it); }
       		| item					{ list_new_with (&$$, $1.it); }

item		: IDENT ':' type			{ item (&$$, $1.s, $3.ty); }
      		;

type		: I8					{ type_simple (&$$, T_I8); }
		| I16					{ type_simple (&$$, T_I16); }
		| I32					{ type_simple (&$$, T_I32); }
		| I64					{ type_simple (&$$, T_I64); }
		| U8					{ type_simple (&$$, T_U8); }
		| U16					{ type_simple (&$$, T_U16); }
		| U32					{ type_simple (&$$, T_U32); }
		| U64					{ type_simple (&$$, T_U64); }
		| '[' type ';' expr ']'			{ type_array (&$$, $2.ty, $4.i); }
		| STRUCT IDENT				{ type_name (&$$, $2.s); }
		| struct				{ type_struct (&$$, $1.st); }
		| UNION '{' uitems comma '}'		{ type_union (&$$, &$3); }
		;

uitems		: uitems ',' uitem			{ list_push (&$$, &$1, $3.ui); }
		| uitem					{ list_new_with (&$$, $1.ui); }
		;

uitem		: IDENT ':' type IF cond		{ uitem (&$$, $1.s, $3.ty, $5.co); }
       		;

value		: IDENT					{ val_name (&$$, $1.s); }
       		| INT					{ val_int (&$$, $1.i); }
		;

cond		: IDENT EQ value			{ cond_cmp (&$$, $1.s, $3.val); }
      		;

expr		: add					{ $$ = $1; }
      		;

add		: add '+' mult				{ $$.i = $1.i + $3.i; }
     		| add '-' mult				{ $$.i = $1.i - $3.i; }
		| mult					{ $$ = $1; }
		;

mult		: mult '*' unary			{ $$.i = $1.i * $3.i; }
      		| mult '/' unary			{ $$.i = $1.i / $3.i; }
		| unary					{ $$ = $1; }
		;

unary		: '-' unary				{ $$.i = -$2.i; }
       		| atom					{ $$ = $1; }
		;

atom		: INT					{ $$.i = $1.i; }
      		| SIZEOF '(' type ')'			{ $$.i = sizeof_type ($3.ty); }
      		| '(' expr ')'				{ $$ = $2; }
		;

%%

#define new(T) ((T *)malloc (sizeof (T)))

void type_simple (YYSTYPE *y, enum type_type type)
{
	y->ty = new (struct type);
	y->ty->type = type;
}

void type_array (YYSTYPE *y, struct type *inner, size_t len)
{
	y->ty = new (struct type);
	y->ty->type = T_ARRAY;
	y->ty->inner = inner;
	y->ty->len = len;
}

void type_name (YYSTYPE *y, char *s)
{
	y->ty = new (struct type);
	y->ty->type = T_NAME;
	y->ty->name = s;
}

void type_struct (YYSTYPE *y, struct structure *st)
{
	y->ty = new (struct type);
	y->ty->type = T_STRUCT;
	y->ty->st = st;
}

void item (YYSTYPE *y, char *name, struct type *type)
{
	y->it = new (struct item);
	y->it->name = name;
	y->it->type = type;
}

void list_new (YYSTYPE *y)
{
	y->list.len = 0;
	y->list.cap = 10;
	y->list.ptr = calloc (y->list.cap + 1, sizeof (void *));
}

void list_new_with (YYSTYPE *y, void *e)
{
	list_new (y);
	y->list.len = 1;
	y->list.ptr[0] = e;
}

void list_push (YYSTYPE *y, YYSTYPE *o, void *e)
{
	*y = *o;
	if (y->list.len == y->list.cap) {
		y->list.cap *= 2;
		y->list.ptr = reallocarray (y->list.ptr, y->list.cap + 1, sizeof (void *));
	}

	y->list.ptr[y->list.len++] = e;
}

void *list_fin (YYSTYPE *y)
{
	y->list.ptr[y->list.len] = NULL;
	return y->list.ptr;
}

void structure (YYSTYPE *y, char *name, YYSTYPE *items)
{
	y->st = new (struct structure);
	y->st->name = name;
	y->st->items = list_fin (items);
}

struct structure **parse (void)
{
	if (yyparse () != 0)
		return NULL;

	return list_fin (&yyval);
}

void val_name (YYSTYPE *y, char *name)
{
	y->val = new (struct value);
	y->val->type = V_NAME;
	y->val->s = name;
}

void val_int (YYSTYPE *y, int i)
{
	y->val = new (struct value);
	y->val->type = V_INT;
	y->val->i = i;
}

void cond_cmp (YYSTYPE *y, char *l, struct value *r)
{
	y->co = new (struct cond);
	y->co->type = C_EQ;
	y->co->cmp.left = l;
	y->co->cmp.right = r;
}

void uitem (YYSTYPE *y, char *name, struct type *type, struct cond *co)
{
	y->ui = new (struct uitem);
	y->ui->name = name;
	y->ui->type = type;
	y->ui->cond = co;
}

void type_union (YYSTYPE *y, YYSTYPE *i)
{
	y->ty = new (struct type);
	y->ty->type = T_UNION;
	y->ty->un = list_fin (i);
}

int sizeof_type (const struct type *ty)
{
	int x = 0;

	switch (ty->type) {
	case T_I8:
	case T_U8:
		return 1;
	case T_I16:
	case T_U16:
		return 2;
	case T_I32:
	case T_U32:
		return 4;
	case T_I64:
	case T_U64:
		return 8;
	case T_ARRAY:
		return ty->len * sizeof_type (ty->inner);
	case T_NAME:
		yyerror ("sizeof (name) is not supported");
		return -1;
	case T_STRUCT:
		for (struct item **it = ty->st->items; *it != NULL; ++it) {
			x += sizeof_type ((*it)->type);
		}
		return x;
	case T_UNION:
		for (struct uitem **ui = ty->un; *ui != NULL; ++ui) {
			int z = sizeof_type ((*ui)->type);
			if (z > x)
				z = x;
		}
		return x;
	}
}


