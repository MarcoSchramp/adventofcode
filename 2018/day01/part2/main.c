#include <stdio.h>
#include <stdlib.h>

struct valuechain {
	struct valuechain* next;
	int value;
};

struct valuechain* chain = NULL;
struct valuechain* inputchain = NULL;
void push(int value)
{
	struct valuechain * valuechain = malloc(sizeof *valuechain);
	valuechain->next = chain;
	valuechain->value = value;
	chain = valuechain;
}

int find(int value)
{
	for(struct valuechain* vc = chain; vc; vc=vc->next)
		if (vc->value == value) return 1;
	return 0;
}

void printvaluechain(int value)
{
	for(struct valuechain* vc = chain; vc; vc=vc->next)
		printf ("%s%d%s", vc->value == value ? "$" : "", vc->value, vc ->next ? " -> ": "");
	printf ("\n");
}

int main() 
{
	char line[100];
	int values[2000];
	int lastvalue = 0;
	int freq = 0;
	push(freq);
	while (fgets(line, sizeof line, stdin)) {
		values[lastvalue++] = atoi(line);
	}
	int i = 0;
	push(0);
	while(1) {
		freq += values[i++ % lastvalue];
		if (find(freq)) {
			printf ("reached %d\n", freq);
			// printvaluechain(freq);
			break;
		}
		push (freq);
	}
	return 0;
}
