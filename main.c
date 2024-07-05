#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <err.h>
#include "ast.h"

#define DST_LITTLE_ENDIAN 1234
#define DST_BIG_ENDIAN 4321
#define DST_DEFAULT_ENDIAN DST_LITTLE_ENDIAN

void gen (struct structure **, int from, int to);
struct structure **parse (void);

int parse_endian2 (const char *s)
{
	if (strcmp (s, "little") == 0) {
		return DST_LITTLE_ENDIAN;
	} else if (strcmp (s, "big") == 0) {
		return DST_BIG_ENDIAN;
	} else {
		errx (1, "invalid endianness: %s", s);
	}
}

void parse_endian (char *s, int *from, int *to)
{
	char *colon;

	colon = strchr (s, ':');

	if (colon != NULL) {
		*colon = '\0';
		*from = parse_endian2 (s);
		*to = parse_endian2 (colon + 1);
		*colon = ':';
	} else {
		*from = *to = parse_endian2 (s);
	}
}

int usage (void)
{
	fputs ("usage: destruct [-e endian[:endian]]\n", stderr);
	return 1;
}

int main (int argc, char *argv[])
{
	struct structure **file;
	int from = DST_DEFAULT_ENDIAN, to = DST_DEFAULT_ENDIAN;
	int option;

	while ((option = getopt (argc, argv, "e:")) != -1) {
		switch (option) {
		case 'e':
			parse_endian (optarg, &from, &to);
			break;
		default:
			return usage ();
		}
	}
	
	argv += optind;
	argc -= optind;

	if (argc == 1) {
		if (freopen (argv[0], "r", stdin) == NULL)
			err (1, "cannot open '%s'", argv[0]);
	} else if (argc > 1) {
		return usage ();
	}

	file = parse ();

	if (file == NULL) {
		puts ("parsing failed");
		return 1;
	}

	gen (file, from, to);

	return 0;
}
