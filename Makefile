OBJ = parse.o lex.o gen.o main.o

all: destruct

run: destruct
	./destruct -H test.h -o test.c test.txt
	cat test.h test.c
	cc -c -o /dev/null test.c

clean:
	rm -f destruct destruct.inc y.tab.h test.[ch] *.o *.core

destruct: destruct.inc ${OBJ}
	${CC} -o $@ ${OBJ}

destruct.inc: destruct.h
	sed "s/\$$/\\\\n/; s/$$(printf '\t')/\\\\t/g" < destruct.h | tr -d '\r\n' | sed 's/^/"/; s/$$/"/' > $@
