BUILT_SOURCES = lex.c parse.h parse.c destruct.inc
AM_CFLAGS = -Wall -Wextra
AM_YFLAGS = -d
bin_PROGRAMS = destruct
destruct_SOURCES = lex.l parse.y gen.c main.c

full-clean: distclean
	rm -rf .deps autom4te.cache build-aux
	rm -f Makefile.in aclocal.m4 config.h.in configure
	rm -f lex.c parse.c parse.h

destruct.inc: ${top_srcdir}/destruct.h
	${SED} "s/\$$/\\\\n/; s/$$(printf '\t')/\\\\t/g" < ${top_srcdir}/destruct.h | tr -d '\r\n' | ${SED} 's/^/"/; s/$$/"/' > $@
