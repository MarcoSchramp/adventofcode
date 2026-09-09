#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define NR_OF_INSERTS 50000000

int main(int argc, char* argv[])
{
	int length = 1;
	int currentpos = 0;
	int posonevalue = -1;
	char line[500];

	if (fgets (line, sizeof line, stdin)) {
		int initstep = atoi(line);

	
		for (int i = 1; i <= NR_OF_INSERTS; i++) {
			currentpos = (currentpos + initstep) % length;
			currentpos++;
			length++;
			if (currentpos == 1)
				posonevalue = i;
			
		}
		printf("%d\n", posonevalue);
	}
	return 0;
}
