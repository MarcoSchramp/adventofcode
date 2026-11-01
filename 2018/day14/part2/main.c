#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RANGE 63706100

	char pattern[] = { 6, 3, 7, 0, 6, 1};
//	char pattern[] = { 5, 1, 5, 8, 9};
//	char pattern[] = { 0, 1, 2, 4, 5};
//	char pattern[] = { 5, 9, 4, 1, 4};

int match(char *buffer, int offset)
{
	return !memcmp(buffer+offset - sizeof pattern / sizeof *pattern, pattern, sizeof pattern);
}

int main()
{
	printf ("size = %d, type = %d\n", (int) sizeof pattern, (int) sizeof *pattern);

	char* values = calloc(RANGE+3, sizeof *values);
	int maxvalue = 2;
	int workerpos1 = 0;
	int workerpos2 = 1;

	values[0] = 3;
	values[1] = 7;

	while (1)
	{
		if (maxvalue > RANGE) { printf ("Out of memory\n"); exit(EXIT_FAILURE); };
		int v = values[workerpos1] + values[workerpos2];
		if (v < 10) {
			values[maxvalue++] = v;
			if (match (values, maxvalue))
				break;
		}
		else {
			values[maxvalue++] = v / 10;
			if (match (values, maxvalue))
				break;
			if (maxvalue > RANGE) { printf ("Out of memory\n"); exit(EXIT_FAILURE); };
			values[maxvalue++] = v % 10;
			if (match (values, maxvalue))
				break;
		}
		workerpos1 = (workerpos1 + 1 + values[workerpos1]) % maxvalue;
		workerpos2 = (workerpos2 + 1 + values[workerpos2]) % maxvalue;

	}

	printf ("%d recipies before \n", (int) (maxvalue - sizeof pattern/ sizeof *pattern));
	
	return 0;
}

