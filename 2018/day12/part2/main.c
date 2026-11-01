#include <stdlib.h>
#include <stdio.h>
#include <string.h>


#define TOTALGENERATIONS 50000000000L
#define GENERATIONS 1000

struct modifier {
	struct modifier* next;
	char* pattern;
	char outcome;
};

struct pots {
	char *state;
	int offset;
};


void fixstate(struct pots* pots)
{
	int prepend = 0;
	int postpend = 0;
	int len = strlen(pots->state);
	if (strncmp(pots->state, "....", 4) != 0) prepend = 1;
	if (strncmp(pots->state+len-4, "....", 4) != 0) postpend = 1;
	if (!prepend && !postpend)
		return ;
	char* result = malloc (len + prepend * 4 + postpend * 4 + 1);
	sprintf (result, "%s%s%s", prepend ? "...." : "", pots->state, postpend ? "...." : "");
	free (pots->state);
	pots->offset -= prepend * 4;
	pots->state = result;
}

int main()
{
	struct pots pots;
	char line[2000];

	fgets(line, sizeof line, stdin);
	char * initstate = strtok(line, "initial state: \n");
	pots.state = strdup(initstate);
	pots.offset = 0;

	// Skip empty line
	fgets(line, sizeof line, stdin);

	struct modifier* modifierlist;
	while (fgets(line, sizeof line, stdin) != NULL) {
		char* pattern = strtok(line, "=> \n");
		char* outcome = strtok(NULL, "=> \n");
		struct modifier* new = malloc (sizeof *new);
		new->next = modifierlist;
		modifierlist = new;
		new->pattern = strdup(pattern);
		new->outcome = *outcome;
	}

	long lasttotal = 0;
	long totalincrease = 0;
	for (long i = 0; i < GENERATIONS; i++) {

		fixstate(&pots);

		char *targetstate = strdup(pots.state);
		int lastpos = strlen(pots.state) - 5;
		for (int pos = 0; pos  < lastpos; pos++) {
			for (struct modifier* m = modifierlist; m; m = m->next) {
				if (strncmp(pots.state + pos, m->pattern, 5) == 0) {
					targetstate[pos + 2] = m->outcome;
					break; // Only for efficiency
				}
			}
		}
		free(pots.state);
		pots.state = targetstate;

		int potsum = 0;
		for (int i = 0; i < strlen(pots.state); i++) {
			if (pots.state[i] == '#')
				potsum += i + pots.offset;
		}
		totalincrease = potsum - lasttotal;
		lasttotal = potsum;
	}
	long total = lasttotal + (TOTALGENERATIONS - GENERATIONS) * totalincrease;
	printf ("After %ld generations: %ld\n", TOTALGENERATIONS, total);

	return 0;
}
