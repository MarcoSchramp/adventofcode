#include<stdlib.h>
#include<stdio.h>

#define NR_OF_PLAYERS 473
#define NR_OF_ROUNDS 7090400

struct marble {
	struct marble* previous;
	struct marble* next;
	int value;
};

struct marble* current;

int main()
{
	current = malloc(sizeof *current);
	current->previous = current;
	current->next = current;
	current->value = 0;
	
	long score[NR_OF_PLAYERS];
	for (int i = 0; i < NR_OF_PLAYERS; i++) score[i] = 0;

	for (int round = 1 ; round <= NR_OF_ROUNDS; round++) {
		//printf ("(%2d) ", current->value);
		//for (struct marble* m = current->next; m != current; m = m->next)
		//	printf ("%2d ", m->value);
		//printf ("\n");
			
		if (round % 23 == 0) {
			int player = round % NR_OF_PLAYERS;
			score[player] += round;
			struct marble *to_remove = current->previous->previous->previous->previous->previous->previous->previous;
			score[player] += to_remove->value;
			current = to_remove->next;
			to_remove->previous->next = to_remove->next;
			to_remove->next->previous = to_remove->previous;
			free(to_remove);
		}
		else {
			struct marble * insertionpoint = current->next->next;
			struct marble * new = malloc (sizeof *new);
			new->value = round;
			new->previous = insertionpoint->previous;
			new->next = insertionpoint;
			new->next->previous = new;
			new->previous->next = new;
			current = new;
		}
	}
	long maxscore = 0;
	for (int i = 0; i < NR_OF_PLAYERS; i++)  {
		printf ("Player %2d has score %5ld\n", i, score[i]);
		if (maxscore < score[i])
			maxscore = score[i];
	}
	printf ("Highscore = %ld\n", maxscore);
}
