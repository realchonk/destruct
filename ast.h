#ifndef FILE_AST_H
#define FILE_AST_H
#include <stdio.h>

enum type_type {
	T_I8,
	T_I16,
	T_I32,
	T_I64,
	T_U8,
	T_U16,
	T_U32,
	T_U64,
	T_ARRAY,
	T_NAME,
	T_STRUCT,
	T_UNION,
};

struct type {
	enum type_type type;
	union {
		struct {
			struct type *inner;
			size_t len;
		};
		char *name;
		struct structure *st;
		struct uitem **un;
	};
};

struct item {
	char *name;
	struct type *type;
};

struct structure {
	char *name;
	struct item **items;
};

enum value_type {
	V_NAME,
	V_INT,
};

struct value {
	enum value_type type;
	union {
		char *s;
		int i;
	};
};

enum cond_type {
	C_EQ,
};

struct cond {
	enum cond_type type;
	union {
		struct {
			char *left;
			struct value *right;
		} cmp;
	};
};

struct uitem {
	char *name;
	struct type *type;
	struct cond *cond;
};

void gen (struct structure **, const char *hdrpath, FILE *hdr, FILE *src, int from, int to);
struct structure **parse (void);

#endif // FILE_AST_H
