%{
#include <stdlib.h>
#include "ast.h"

int yylex (void);
void yyerror (const char *, ...);

static struct list file;

struct list list_new (void);
struct list list_new_with (void *);
struct list list_push (struct list, void *);
struct item *item (char *, struct type *);
struct uitem *uitem (char *, struct type *, struct cond *);
struct cond *cond_cmp (char *, struct value *);
struct structure *structure (char *, struct list);
struct type *type_simple (enum type_type);
struct type *type_name (char *);
struct type *type_int (int);
struct type *type_struct (struct structure *);
struct type *type_union (struct list);
struct type *type_array (struct type *, size_t);
struct value *val_name (char *);
struct value *val_int (int);

int sizeof_type (const struct type *);
%}

%union {
	struct structure *st;
	struct value *val;
	struct uitem *ui;
	struct item *it;
	struct type *ty;
	struct cond *co;
	char *s;
	int i;

	struct list {
		void **ptr;
		size_t len, cap;
	} list;
};

%token <s> IDENT
%token <i> INT
%token SIZEOF STRUCT UNION CONST IF EQ
%token I8 I16 I32 I64 U8 U16 U32 U64

%type <list> file items uitems 
%type <val> value
%type <ty> type
%type <st> struct
%type <it> item
%type <ui> uitem
%type <co> cond
%type <s> ident

%type <i> expr add mult unary atom

%%

top		: file					{ file = $1; }
     		;


file		: file struct ';'			{ $$ = list_push ($1, $2); }
      		| struct ';'				{ $$ = list_new_with ($1); }
		;

struct		: STRUCT ident '{' items comma '}' 	{ $$ = structure ($2, $4); }
		;

ident		: IDENT					{ $$ = $1; }
       		|					{ $$ = NULL; }
		;

comma		: ',' | ;

items		: items ',' item			{ $$ = list_push ($1, $3); }
       		| item					{ $$ = list_new_with ($1); }

item		: IDENT ':' type			{ $$ = item ($1, $3); }
      		;

type		: I8					{ $$ = type_simple (T_I8); }
		| I16					{ $$ = type_simple (T_I16); }
		| I32					{ $$ = type_simple (T_I32); }
		| I64					{ $$ = type_simple (T_I64); }
		| U8					{ $$ = type_simple (T_U8); }
		| U16					{ $$ = type_simple (T_U16); }
		| U32					{ $$ = type_simple (T_U32); }
		| U64					{ $$ = type_simple (T_U64); }
		| '[' type ';' expr ']'			{ $$ = type_array ($2, $4); }
		| STRUCT IDENT				{ $$ = type_name ($2); }
		| struct				{ $$ = type_struct ($1); }
		| UNION '{' uitems comma '}'		{ $$ = type_union ($3); }
		;

uitems		: uitems ',' uitem			{ $$ = list_push ($1, $3); }
		| uitem					{ $$ = list_new_with ($1); }
		;

uitem		: IDENT ':' type IF cond		{ $$ = uitem ($1, $3, $5); }
       		;

value		: IDENT					{ $$ = val_name ($1); }
       		| INT					{ $$ = val_int ($1); }
		;

cond		: IDENT EQ value			{ $$ = cond_cmp ($1, $3); }
      		;

expr		: add					{ $$ = $1; }
      		;

add		: add '+' mult				{ $$ = $1 + $3; }
     		| add '-' mult				{ $$ = $1 - $3; }
		| mult					{ $$ = $1; }
		;

mult		: mult '*' unary			{ $$ = $1 * $3; }
      		| mult '/' unary			{ $$ = $1 / $3; }
		| unary					{ $$ = $1; }
		;

unary		: '-' unary				{ $$ = -$2; }
       		| atom					{ $$ = $1; }
		;

atom		: INT					{ $$ = $1; }
      		| SIZEOF '(' type ')'			{ $$ = sizeof_type ($3); }
      		| '(' expr ')'				{ $$ = $2; }
		;

%%

#define new(T) ((T *)malloc (sizeof (T)))

struct list list_new (void)
{
	struct list l;
	l.len = 0;
	l.cap = 10;
	l.ptr = calloc (l.cap + 1, sizeof (void *));
	return l;
}

struct list list_new_with (void *e)
{
	struct list l = list_new ();
	l.len = 1;
	l.ptr[0] = e;
	return l;
}

struct list list_push (struct list l, void *e)
{
	if (l.len == l.cap) {
		l.cap *= 2;
		l.ptr = reallocarray (l.ptr, l.cap + 1, sizeof (void *));
	}

	l.ptr[l.len++] = e;
	return l;
}

void *list_fin (struct list l)
{
	l.ptr[l.len] = NULL;
	return l.ptr;
}

struct type *type_simple (enum type_type type)
{
	struct type *ty = new (struct type);
	ty->type = type;
	return ty;
}

struct type *type_array (struct type *inner, size_t len)
{
	struct type *ty = new (struct type);
	ty->type = T_ARRAY;
	ty->inner = inner;
	ty->len = len;
	return ty;
}

struct type *type_name (char *s)
{
	struct type *ty = new (struct type);
	ty->type = T_NAME;
	ty->name = s;
	return ty;
}

struct type *type_struct (struct structure *st)
{
	struct type *ty = new (struct type);
	ty->type = T_STRUCT;
	ty->st = st;
	return ty;
}

struct type *type_union (struct list items)
{
	struct type *ty = new (struct type);
	ty->type = T_UNION;
	ty->un = list_fin (items);
	return ty;
}

struct item *item (char *name, struct type *type)
{
	struct item *it = new (struct item);
	it->name = name;
	it->type = type;
	return it;
}

struct structure *structure (char *name, struct list items)
{
	struct structure *st = new (struct structure);
	st->name = name;
	st->items = list_fin (items);
	return st;
}

struct value *val_name (char *name)
{
	struct value *val = new (struct value);
	val->type = V_NAME;
	val->s = name;
	return val;
}

struct value *val_int (int i)
{
	struct value *val = new (struct value);
	val->type = V_INT;
	val->i = i;
	return val;
}

struct cond *cond_cmp (char *l, struct value *r)
{
	struct cond *co = new (struct cond);
	co->type = C_EQ;
	co->cmp.left = l;
	co->cmp.right = r;
	return co;
}

struct uitem *uitem (char *name, struct type *type, struct cond *co)
{
	struct uitem *ui = new (struct uitem);
	ui->name = name;
	ui->type = type;
	ui->cond = co;
	return ui;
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
	default:
		abort ();
	}
}

struct structure **parse (void)
{
	if (yyparse () != 0)
		return NULL;

	return list_fin (file);
}

