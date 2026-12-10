#include <stdio.h>
#include <string.h>

struct { char* pattern; unsigned long start, millions, length ; } tests[] = {
	{ "abcde",	60,	              0,	8 }, // Test for part 1
	{ "abcde",	60,	100000000000000UL,	8 }, // Test for part 2
	{ "thbdfwsv",	1458,	              0,	16 }, // Puzzle input for part 1
	{ "thbdfwsv",	1458,	100000000000000UL,	16 }}; // Puzzle input for part 2


unsigned long Noffset(unsigned long N, int len)
{
	return N*(N+1)/2 + len;
}

unsigned long findN(unsigned long X, int len)
{
	unsigned long end = 1;
	while (X > Noffset(end, len))  
		end <<= 1;
	end <<= 1;

	// From here start highlow/game
	unsigned long result = 0;
	while (end >>= 1) {
		if (Noffset(end | result, len) <= X)
			result = result |end;
	}
	return result;
}

int main (void)
{

	for (unsigned int test = 0; test  < (sizeof tests / sizeof *tests); test++) {
		size_t len = strlen(tests[test].pattern);
		printf ("pattern = %s, start = %lu, length = %lu: ",
			tests[test].pattern,
			tests[test].start + tests[test].millions,
			tests[test].length);
		for (size_t i = tests[test].start + tests[test].millions - len -1; i < tests[test].start + tests[test].millions + tests[test].length - len - 1; i++) {
			unsigned long X = i + len;
			while (X > len) {
				unsigned long N = findN(X, len);	// Find the index where this range source starts
				unsigned long R = Noffset(N, len);	// Find the index where this range target starts
				unsigned long C = X - R; // Position in target range
				unsigned long D = N - C; // Position in source range
				X = N + D;
			}

			putchar (test[tests].pattern[X % len]);
			fflush(stdout);
		}
		putchar ('\n');
	}


	return 0;
}
