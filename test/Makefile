DESTRUCT = ../destruct
ENDIAN = little

all: test test.bin

run: all
	./test

clean:
	rm -f test test.bin data.[ch] *.o

test: main.o data.o
	${CC} -o $@ main.o data.o

test.bin:
	printf '%-16.16s\777\0\0\0\002\0\0\0\x55\x01\0\0\0\0\0\0' "Hello World" > $@

main.o: data.h

data.c data.h: data.dst
	${DESTRUCT} -e ${ENDIAN} -H data.h -o data.c data.dst

