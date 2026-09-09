#include <stdio.h>
#include <stdlib.h>

struct statestack {
	int nodecount;
	int score;
	int level;
	struct statestack* next;
}* statestacktop = NULL;

int main()
{
	int c;
	int ingarbage = 0;
	int exfound = 0;
	int garbagecount = 0;
	while ((c = getc(stdin)) != EOF) {
		if (c=='\n')
			continue;
		if (c == '{' && !ingarbage) {
			/* push */
			struct statestack *new = malloc (sizeof(*new));
			new->nodecount = 0;
			new->next = statestacktop;
			new->level = statestacktop ? statestacktop->level + 1 : 1;
			new->score = statestacktop ? statestacktop->level + 1 : 1;
			statestacktop = new;
		}
		else if (c == '}' && !ingarbage) {
			/* pop */
			struct statestack *pop = statestacktop;
			statestacktop = pop->next;
			if (statestacktop) 
				statestacktop->score += pop->score;
			else {
				printf("Pop : score: %d\n", pop->score);
				printf("Garbagecount = %d\n", garbagecount);
				garbagecount = 0;
			}
			free(pop);
		}
		if (c == '<' && !ingarbage) {
			ingarbage = 1;
			continue;
		}
		if (c == '!' && ingarbage && !exfound) {
			exfound = 1;
			continue;
		}
		if (c == '>' && !exfound) {
			ingarbage = 0;
			continue;
		}
		if (ingarbage && !exfound) {
			printf ("%c", c);
			garbagecount++;
		}
		exfound = 0;
	}
}
