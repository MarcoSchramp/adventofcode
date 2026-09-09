
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_DEPTH 100

int fw_layers[MAX_DEPTH];

int scannerpos(int range, int time)
{
	if (range == 1) return 0;
	int longpos = time % ((range - 1) *2);
	if (longpos >= range)
		longpos =  2*(range -1) - longpos;
	return longpos;
}

int score(int delay)
{
	int score = 0;
	for (int i = 0; i < MAX_DEPTH; i++)
		if (scannerpos(fw_layers[i],i+delay) == 0) {
			score += fw_layers[i]*(i+delay);
		}
	return score;
}

int main (int  argc, char* argv[])
{
	char line[200];

	for (int range = 1; range < 5; range++) {
		for (int time = 0; time < 10; time++)
			printf ("%d --> %d/%d\n", time, scannerpos(range, time), range);
	}

	memset(fw_layers, 0, sizeof fw_layers);
	while (fgets(line, sizeof line, stdin) != NULL) {
		int depth = atoi(strtok(line, ": \n"));
		int range = atoi(strtok(NULL, ": \n"));
		fw_layers[depth] =  range;
	}
	int zeroscore= score(0);
	printf ("Score = %d\n", zeroscore);
	int delay;
	for(delay = 0; score(delay); delay++)
		;

	printf ("Safe delay = %d\n", delay);
	return 0;
}
