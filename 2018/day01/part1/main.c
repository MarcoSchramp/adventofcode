#include <stdio.h>
#include <stdlib.h>

int main()
{
	char line[100];
	int freq = 0;

	while (fgets(line, sizeof line, stdin) != NULL) 
		freq += atoi(line);
	printf ("Resulting frequence = %d\n", freq);
	return 0;
}
