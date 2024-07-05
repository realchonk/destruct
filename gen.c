#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <err.h>
#include "ast.h"

static struct structure **file;

struct structure *get_struct (const char *name)
{
	for (struct structure **i = file; *i != NULL; ++i) {
		struct structure *st = *i;
		if (strcmp (name, st->name) == 0)
			return st;
	}
	errx (1, "invalid struct: %s", name);
}

size_t size_of_struct (struct structure *st);
size_t size_of_union (struct uitem **u);
size_t size_of (struct type *ty)
{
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
		return ty->len * size_of (ty->inner);
	case T_NAME:
		return size_of_struct (get_struct (ty->name));
	case T_STRUCT:
		return size_of_struct (ty->st);
	case T_UNION:
		return size_of_union (ty->un);
	}
}

size_t size_of_struct (struct structure *st)
{
	size_t sz = 0;

	for (struct item **i = st->items; *i != NULL; ++i) {
		sz += size_of ((*i)->type);
	}

	return sz;
}

size_t size_of_union (struct uitem **u)
{
	size_t sz = 0;

	for (struct uitem **i = u; *i != NULL; ++i) {
		size_t s = size_of ((*i)->type);
		if (s > sz)
			sz = s;
	}

	return sz;
}

size_t align_of_struct (struct structure *st);
size_t align_of_union (struct uitem **u);
size_t align_of (struct type *ty)
{
	switch (ty->type) {
	case T_I8:
	case T_U8:
	case T_I16:
	case T_U16:
	case T_I32:
	case T_U32:
	case T_I64:
	case T_U64:
		return size_of (ty);
	case T_ARRAY:
		return align_of (ty->inner);
	case T_NAME:
		return align_of_struct (get_struct (ty->name));
	case T_STRUCT:
		return align_of_struct (ty->st);
	case T_UNION:
		return align_of_union (ty->un);
	}
}

size_t align_of_struct (struct structure *st)
{
	size_t al = 0;

	for (struct item **i = st->items; *i != NULL; ++i) {
		size_t a = align_of ((*i)->type);
		if (a > al)
			al = a;
	}

	return al;
}

size_t align_of_union (struct uitem **u)
{
	size_t al = 0;

	for (struct uitem **i = u; *i != NULL; ++i) {
		size_t a = align_of ((*i)->type);
		if (a > al)
			al = a;
	}

	return al;
}

size_t align (size_t offset, size_t alignment)
{
	return (offset + alignment - 1) & -alignment;
}

void prindent (FILE *out, int ind)
{
	for (int i = 0; i < ind; ++i)
		fputc ('\t', out);
}

void print_value (FILE *out, struct value *v)
{
	switch (v->type) {
	case V_NAME:
		fprintf (out, "%s", v->s);
		break;
	case V_INT:
		fprintf (out, "%d", v->i);
		break;
	}
}

void print_cond (FILE *out, struct cond *co, const char *prefix)
{
	switch (co->type) {
	case C_EQ:
		fprintf (out, "%s%s == ", prefix, co->cmp.left);
		print_value (out, co->cmp.right);
		break;
	}
}

void print_item2 (FILE *out, struct type *ty, const char *name, int indent)
{
	switch (ty->type) {
	case T_I8:
		fprintf (out, "int8_t %s", name);
		break;
	case T_I16:
		fprintf (out, "int16_t %s", name);
		break;
	case T_I32:
		fprintf (out, "int32_t %s", name);
		break;
	case T_I64:
		fprintf (out, "int64_t %s", name);
		break;
	case T_U8:
		fprintf (out, "uint8_t %s", name);
		break;
	case T_U16:
		fprintf (out, "uint16_t %s", name);
		break;
	case T_U32:
		fprintf (out, "uint32_t %s", name);
		break;
	case T_U64:
		fprintf (out, "uint64_t %s", name);
		break;
	case T_ARRAY:
		print_item2 (out, ty->inner, name, indent);
		fprintf (out, "[%zu]", ty->len);
		break;
	case T_NAME:
		fprintf (out, "struct %s %s", ty->name, name);
		break;
	case T_STRUCT:
		fprintf (out, "struct {\n");

		for (struct item **i = ty->st->items; *i != NULL; ++i) {
			struct item *it = *i;
			prindent (out, indent + 1);
			print_item2 (out, it->type, it->name, indent + 1);
			fputs (";\n", out);
		}

		prindent (out, indent);
		fprintf (out, "} %s", name);
		break;
	case T_UNION:
		fputs ("union {\n", out);

		for (struct uitem **i = ty->un; *i != NULL; ++i) {
			struct uitem *ui = *i;
			prindent (out, indent + 1);
			print_item2 (out, ui->type, ui->name, indent + 1);
			fprintf (out, "; // if ");
			print_cond (out, ui->cond, "");
			fputc ('\n', out);
		}

		prindent (out, indent);
		fprintf (out, "} %s", name);
		break;
	}
}

void print_item (FILE *out, struct item *it)
{
	fputc ('\t', out);
	print_item2 (out, it->type, it->name, 1);
	fputs (";\n", out);
}

void print_structure (FILE *out, struct structure *st)
{
	if (st->name == NULL)
		errx (1, "a top-level structure was declared without a name");

	fprintf (out, "struct %s {\n", st->name);
	for (struct item **it = st->items; *it != NULL; ++it) {
		print_item (out, *it);
	}
	fputs ("};\n\n", out);
}

void encode (FILE *out, size_t *offset, struct type *ty, const char *from, const char *parent, int indent)
{
	size_t sz, off2;
	char *s;

	*offset = align (*offset, align_of (ty));
	sz = size_of (ty);

	switch (ty->type) {
	case T_I8:
	case T_I16:
	case T_I32:
	case T_I64:
	case T_U8:
	case T_U16:
	case T_U32:
	case T_U64:
		prindent (out, indent);
		fprintf (out, "dst_write%zu (out + %zu, %s);\n", sz * 8, *offset, from);
		*offset += sz;
		break;
	case T_ARRAY:
		for (size_t i = 0; i < ty->len; ++i) {
			asprintf (&s, "%s[%zu]", from, i);
			encode (out, offset, ty->inner, s, parent, indent);
			free (s);
		}
		break;
	case T_NAME:
		prindent (out, indent);
		fprintf (out, "encode_%s (out + %zu, &%s);\n", ty->name, *offset, from);
		*offset += sz;
		break;
	case T_STRUCT:
		for (struct item **i = ty->st->items; *i != NULL; ++i) {
			struct item *it = *i;
			asprintf (&s, "%s.%s", from, it->name);
			encode (out, offset, it->type, s, from, indent);
			free (s);
		}
		break;
	case T_UNION:
		prindent (out, indent);
		for (struct uitem **i = ty->un; *i != NULL; ++i) {
			struct uitem *ui = *i;
			char *prefix;

			asprintf (&prefix, "%s.", parent);
			fputs ("if (", out);
			print_cond (out, ui->cond, prefix);
			fputs (") {\n", out);
			free (prefix);

			off2 = *offset;
			asprintf (&s, "%s.%s", from, ui->name);
			encode (out, &off2, ui->type, s, parent, indent + 1);
			free (s);
			prindent (out, indent);
			fputs ("} else ", out);
		}
		fputs (";\n", out);
		*offset += size_of_union (ty->un);
		break;
	}
}

void print_encode (FILE *out, struct structure *st)
{
	fprintf (out, "static void encode_%s (uint8_t *out, const struct %s *in)\n{\n", st->name, st->name);

	size_t offset = 0;

	for (struct item **i = st->items; *i != NULL; ++i) {
		struct item *it = *i;
		char *from;

		asprintf (&from, "in->%s", it->name);
		encode (out, &offset, it->type, from, "(*in)", 1);
		free (from);
	}

	fputs ("}\n\n", out);
}

void decode (FILE *out, size_t *offset, struct type *ty, const char *into, const char *parent, int indent)
{
	size_t sz, off2;
	char *s;

	*offset = align (*offset, align_of (ty));
	sz = size_of (ty);

	switch (ty->type) {
	case T_I8:
	case T_I16:
	case T_I32:
	case T_I64:
	case T_U8:
	case T_U16:
	case T_U32:
	case T_U64:
		prindent (out, indent);
		fprintf (out, "%s = dst_read%zu (in + %zu);\n", into, sz * 8, *offset);
		*offset += sz;
		break;
	case T_ARRAY:
		for (size_t i = 0; i < ty->len; ++i) {
			asprintf (&s, "%s[%zu]", into, i);
			decode (out, offset, ty->inner, s, parent, indent);
			free (s);
		}
		break;
	case T_NAME:
		prindent (out, indent);
		fprintf (out, "decode_%s (&%s, in + %zu);\n", ty->name, into, *offset);
		*offset += sz;
		break;
	case T_STRUCT:
		for (struct item **i = ty->st->items; *i != NULL; ++i) {
			struct item *it = *i;
			asprintf (&s, "%s.%s", into, it->name);
			decode (out, offset, it->type, s, into, indent);
			free (s);
		}
		break;
	case T_UNION:
		prindent (out, indent);
		for (struct uitem **i = ty->un; *i != NULL; ++i) {
			struct uitem *ui = *i;
			char *prefix;

			asprintf (&prefix, "%s.", parent);
			fputs ("if (", out);
			print_cond (out, ui->cond, prefix);
			fputs (") {\n", out);
			free (prefix);

			off2 = *offset;
			asprintf (&s, "%s.%s", into, ui->name);
			decode (out, &off2, ui->type, s, parent, indent + 1);
			free (s);
			prindent (out, indent);
			fputs ("} else ", out);
		}
		fputs (";\n", out);
		*offset += size_of_union (ty->un);
		break;
	}
}

void print_decode (FILE *out, struct structure *st)
{
	fprintf (out, "static void decode_%s (struct %s *out, uint8_t *in)\n{\n", st->name, st->name);

	size_t offset = 0;

	for (struct item **i = st->items; *i != NULL; ++i) {
		struct item *it = *i;
		size_t sz = size_of (it->type);
		char *into;

		asprintf (&into, "out->%s", it->name);
		decode (out, &offset, it->type, into, "(*out)", 1);
		free (into);
	}

	fputs ("}\n\n", out);
}

void declare (FILE *out, struct structure *st)
{
	fprintf (out, "static void encode_%s (uint8_t *out, const struct %s *in);\n", st->name, st->name);
	fprintf (out, "static void decode_%s (struct %s *out, uint8_t *in);\n", st->name, st->name);
}

static const char *header =
#include "destruct.inc"
;

void include_guard (char *path)
{
	char *s;

	s = strrchr (s, '/');
	if (s != NULL) {
		++s;
	} else {
		s = path;
	}

	for (; *s != '\0'; ++s) {
		switch (*s) {
		case '.':
		case '/':
			*s = '_';
			break;
		default:
			*s = toupper (*s);
			break;
		}
	}
}

void gen (struct structure **f, const char *hdrpath, FILE *hdr, FILE *src, int from, int to)
{
	char *inc = NULL;

	file = f;


	if (hdrpath != NULL) {
		fprintf (src, "#include \"%s\"\n\n", hdrpath);
		inc = strdup (hdrpath);
		include_guard (inc);
		fprintf (hdr, "#ifndef FILE_%s\n", inc);
		fprintf (hdr, "#define FILE_%s\n", inc);
	}

	fputs ("#include <stdint.h>\n\n", hdr);

	fprintf (src, "#ifndef DST_FROM_ENDIAN\n");
	fprintf (src, "# define DST_FROM_ENDIAN %d\n", from);
	fprintf (src, "#endif\n\n");

	fprintf (src, "#ifndef DST_TO_ENDIAN\n");
	fprintf (src, "# define DST_TO_ENDIAN %d\n", to);
	fprintf (src, "#endif\n\n");

	fputs (header, src);
	fputc ('\n', src);


	// Declare the structures
	for (struct structure **st = file; *st != NULL; ++st) {
		print_structure (hdr, *st);
	}

	// Define functions
	for (struct structure **i = file; *i != NULL; ++i) {
		struct structure *st = *i;
		declare (hdr, st);
		print_encode (src, st);
		print_decode (src, st);
	}

	if (inc != NULL)
		fprintf (hdr, "\n#endif // FILE_%s\n", inc);
}
