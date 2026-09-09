#include <stdio.h>
#include<stdlib.h>

#define MAXPROG 2000


int main(int argc, char* argv[])
{
	char line[200];
	int program[MAXPROG];
	int program_end = 0;

	while (gets(line) != NULL) {
//	while (fgets(line, sizeof line, stdin) != NULL) {
		program[program_end++] = atoi(line);
	}

	int pc = 0;
	int stepcount = 0;

	while (pc >= 0 && pc < program_end) {
		int newpc =  pc+program[pc];
		if (program[pc] >= 3)
			program[pc]--;
		else
			program[pc]++;
		pc = newpc;
		stepcount++;
	}
	printf ("%d steps\n", stepcount);
	return 0;
}
