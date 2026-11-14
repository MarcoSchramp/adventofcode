
#include <stdio.h>
#include <stdlib.h>

struct bot {
	long x;
	long y;
	long z;
	long range;
};

struct botlist {
	struct bot* bot;
	struct botlist* next;
};


struct botlist* readbotlist()
{
	struct botlist* botlist = NULL;
	// That should be long enough
	char line[1000];

	while (fgets(line, sizeof line, stdin) != NULL) {
		long x;
		long y;
		long z;
		long range;
		sscanf(line, "pos=<%ld,%ld,%ld>, r=%ld", &x, &y, &z, &range);

		struct bot* bot = malloc (sizeof *bot);
		bot->x = x;
		bot->y = y;
		bot->z = z;
		bot->range = range;

		struct botlist* newbotlist = malloc (sizeof *newbotlist);
		newbotlist->bot = bot;
		newbotlist->next = botlist;
		botlist = newbotlist;
	}
	return botlist;
}
	

long labs(long x) { return x < 0? -x : x; }

long distance(struct bot* left, struct bot* right)
{

	long d = labs(left->x - right->x) + labs(left->y - right->y) + labs(left->z - right->z);

	printf ("d=%10ld ", d);
	printf ("left->x=%10ld, left->y=%10ld, left->z=%10ld --", left->x, left->y, left->z);
	printf ("right->x=%10ld, right->y=%10ld, right->z=%10ld\n", right->x, right->y, right->z);
	return d;
}

int main(void)
{
	struct botlist* botlist = readbotlist();
	struct bot* strongestbot = NULL;
	for (struct botlist* bl = botlist; bl ; bl=bl->next)
		if (!strongestbot || bl->bot->range > strongestbot->range)
			strongestbot = bl->bot;

	int controlcount = 0;
	for (struct botlist* bl = botlist; bl ; bl=bl->next)
		if (distance(bl->bot, strongestbot) <= strongestbot->range)
			controlcount++;

	printf ("%d robots under control of the strongest bot\n", controlcount);

	return 0;
}


