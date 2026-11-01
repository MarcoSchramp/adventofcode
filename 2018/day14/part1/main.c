#include <stdio.h>
#include <stdlib.h>

#define RANGE (10 + 637061)

int main()
{
	char* values = calloc(RANGE+3, sizeof *values);
	int maxvalue = 2;
	int workerpos1 = 0;
	int workerpos2 = 1;

	values[0] = 3;
	values[1] = 7;

	while (maxvalue < RANGE)
	{
		int v = values[workerpos1] + values[workerpos2];
		if (v < 10)
			values[maxvalue++] = v;
		else {
			values[maxvalue++] = v / 10;
			values[maxvalue++] = v % 10;
		}
		workerpos1 = (workerpos1 + 1 + values[workerpos1]) % maxvalue;
		workerpos2 = (workerpos2 + 1 + values[workerpos2]) % maxvalue;

	}

	for (int i = maxvalue - 10; i < maxvalue; i++)
		printf ("%d", values[i]);
	printf("\n");
	
	return 0;
}

