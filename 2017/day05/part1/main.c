#include <stdio.h>
#include<stdlib.h>

#define MAXPROG 2000


int main(int argc, char* argv[])
{
	char line[200];
	int program[MAXPROG];
	int program_end = 0;

	while (fgets(line, sizeof line, stdin) != NULL) {
		program[program_end++] = atoi(line);
	}

	int pc = 0;
	int stepcount = 0;

	while (pc >= 0 && pc < program_end) {
		pc += program[pc]++;
		stepcount++;
	}
	printf ("%d steps\n", stepcount);
	return 0;
}
