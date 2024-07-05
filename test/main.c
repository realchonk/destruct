#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <err.h>
#include "data.h"

int main (void)
{
	struct test test;
	uint8_t buffer[sizeof (test)];
	int fd;
       
	fd = open ("test.bin", O_RDONLY);
	if (fd < 0)
		err (1, "cannot open test.bin");

	if (read (fd, buffer, sizeof (buffer)) != sizeof (buffer))
		err (1, "cannot read test.bin");

	decode_test (&test, buffer);

	printf ("name: \"%.16s\"\n", test.name);
	printf ("version: %u\n", (unsigned)test.version);
	printf ("size: %u\n", (unsigned)test.size);
	
	switch (test.size) {
	case 1:
		printf ("byte: %u\n", (unsigned)test.data.byte);
		break;
	case 2:
		printf ("half: %u\n", (unsigned)test.data.half);
		break;
	case 4:
		printf ("word: %u\n", (unsigned)test.data.word);
		break;
	case 8:
		printf ("dword: %llu\n", (unsigned long long)test.data.dword);
		break;
	}

	
	close (fd);
}
