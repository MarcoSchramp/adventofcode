#include<stdio.h>
#include<stdlib.h>

struct spinlock {
	struct spinlock* next;
	int value;
};

#define NR_OF_INSERTS 2017



int main(int argc, char* argv[])
{
	struct spinlock* current;

	current = malloc(sizeof *current);
	current->next = current;
	current->value = 0;

	char line[1024];
	if (fgets (line, sizeof line, stdin)) {
		int initstep = atoi(line);

	
		for (int i = 1; i <= 2017; i++) {
			for (int j = 0; j < initstep; j++)
				current = current->next;
			struct spinlock *new = malloc (sizeof *new);
			new->next = current->next;
			current->next = new;
			current = new;
			current->value = i;

		}
		printf("%d\n", current->next->value);
	}
	return 0;
}
