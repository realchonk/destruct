%{
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "parse.h"

void yyerror (const char *, ...);
%}

%option yylineno
%option noyywrap

IDENT		[a-zA-Z_][a-zA-Z0-9_]*

%%

[ \t\r\n\f]+		;
[:;,(){}\[\]+*/-]	return *yytext;

sizeof			return SIZEOF;
struct			return STRUCT;
union			return UNION;
const			return CONST;
if			return IF;
i8			return I8;
i16			return I16;
i32			return I32;
i64			return I64;
u8			return U8;
u16			return U16;
u32			return U32;
u64			return U64;

==			return EQ;

{IDENT}			yylval.s = strdup (yytext); return IDENT;
[1-9][0-9]*		yylval.i = strtol (yytext, NULL, 10); return INT;
0[xX][0-9a-fA-F]+	yylval.i = strtol (yytext + 2, NULL, 16); return INT;
0[bB][01]+		yylval.i = strtol (yytext + 2, NULL, 2); return INT;
0[0-7]*			yylval.i = strtol (yytext, NULL, 8); return INT;

.			yyerror ("invalid input: '%c'", *yytext);

%%

void yyerror (const char *fmt, ...)
{
	va_list ap;

	va_start (ap, fmt);
	fprintf (stderr, "%d: error: ", yylineno);
	vfprintf (stderr, fmt, ap);
	fputc ('\n', stderr);
	exit (1);
}
