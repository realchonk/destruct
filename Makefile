OBJ = parse.o lex.o gen.o main.o

all: destruct

run: destruct
	./destruct < test.txt

clean:
	rm -f destruct destruct.inc y.tab.h *.o *.core

destruct: destruct.inc ${OBJ}
	${CC} -o $@ ${OBJ}

destruct.inc: destruct.h
	sed "s/\$$/\\\\n/; s/$$(printf '\t')/\\\\t/g" < destruct.h | tr -d '\r\n' | sed 's/^/"/; s/$$/"/' > $@
