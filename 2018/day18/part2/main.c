#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXMOVES 1000000000 

#define MAXX 60
#define MAXY 60

#define SPACE '.'
#define TREE '|'
#define LUMBER '#'

typedef char boardtype[MAXY][MAXX+1]; // MAX+1 to accomodate for terminating 0
int maxx = 0;
int maxy = 0;

boardtype* loadboard()
{
	boardtype* board = malloc(sizeof *board);
	memset(board, 0, sizeof *board);
	char line[MAXX + 10];
	while (fgets(line, sizeof line, stdin) != NULL) {
		// terminate before CR or NL
		line[strcspn(line, "\n\r")] = 0;

		if (strlen(line) > MAXX) {
			printf ("Line to long\n");
			exit(EXIT_FAILURE);
		}
		if (maxy >= MAXY) {
			printf ("To many lines\n");
			exit(EXIT_FAILURE);
		}
		int mx = strlen(line);
		if (maxx == 0) // First assignment of maxx, ignore leading empty lines
			maxx = mx;
		if (mx != maxx) {
			printf ("Jagged input file --> Error\n");
			exit(EXIT_FAILURE);
		}
		if (mx)
			strcpy((*board)[maxy++], line);
	}
	return board;
}

boardtype* nextgen(boardtype* in)
{
	boardtype treecount;
	boardtype lumbercount;
	memset(treecount, 0, sizeof treecount);	
	memset(lumbercount, 0, sizeof lumbercount);
	for (int y = 0; y < maxy; y++)
		for (int x = 0; x < maxx; x++) {
			if ((*in)[y][x] == SPACE) continue; // Space --> don't count

			// Determine the board-count
			boardtype* boardcount = (*in)[y][x] == TREE ? &treecount : &lumbercount;

			for (int dy = -1; dy < 2; dy++)
				for (int dx = -1; dx < 2; dx++) {
					// Don't increase the center
					if (!dx && !dy) continue;

					// Some sensible range checks
					if (x + dx < 0) continue;
					if (y + dy < 0) continue;
					if (x + dx >= maxx) continue;
					if (y + dy >= maxy) continue;

					// Increase the neighbour
					(*boardcount)[y+dy][x+dx]++;
				}
		}

	boardtype* resultboard = malloc(sizeof *resultboard);
	memset(resultboard, 0, sizeof *resultboard);

	for (int y = 0; y < maxy; y++)
		for (int x = 0; x < maxx; x++) {
			// Default behaviour: no change
			(*resultboard)[y][x] = (*in)[y][x];

			// test for change behaviour SPACE --> TREE --> LUMBER --> SPACE
			if ((*in)[y][x] == SPACE && treecount[y][x] >= 3) (*resultboard)[y][x] = TREE;
			if ((*in)[y][x] == TREE && lumbercount[y][x] >= 3) (*resultboard)[y][x] = LUMBER;
			if ((*in)[y][x] == LUMBER && (lumbercount[y][x] == 0 || treecount[y][x] == 0)) (*resultboard)[y][x] = SPACE;
		}
	return resultboard;
}

int count(boardtype *board, char type)
{
	int c = 0;
	for (int y = 0; y < maxy; y++)
		for (int x= 0; x < maxx; x++)
			if ((*board)[y][x] == type) c++;
	return c;
}
int calcresource(boardtype* board)
{
	int lumbercount = count(board, LUMBER);
	int treecount = count(board, TREE);
	return lumbercount * treecount;
}

struct boardlist {
	boardtype* board;
	int resource; // For quicktest, before we start doing expensive memcmp
	int moveno;
	struct boardlist* next;
};

struct boardlist* boardlist = NULL;

struct boardlist* addboard(boardtype *board, int moveno)
{
	int resource = calcresource(board);

	for (struct boardlist* b = boardlist; b ; b = b->next) {
		// The resource equality check is a performance optimization
		// this prevents a memcmp operation on many boards
		if (b->resource == resource && !memcmp(b->board, board, sizeof *board))
			return b;
	}
	struct boardlist* new = malloc (sizeof *new);
	new->board = board;
	new->resource= resource;
	new->moveno = moveno;
	new->next = boardlist;
	boardlist = new;
	return new;
}
	

	

int main()
{
	boardtype* board = loadboard();
	int moveno = 0;
	addboard(board, moveno);
	do {
		// Calculate next generation
		moveno++;
		board = nextgen(board);

		// upsert board to list
		// Upsert detects if the board already in place --> returns the previous occurence if this exists
		struct boardlist* foundmove = addboard(board, moveno);

		// Check if a previous version has been found
		if (foundmove->moveno != moveno) {

			// Calculate the generation we need from the generations calculated so far
			printf ("Looping from %d back to  %d\n", moveno, foundmove->moveno);
			int looplength = moveno - foundmove->moveno;
			int foundmoveno = (MAXMOVES - foundmove->moveno) % looplength + foundmove->moveno;
			printf ("After %d at position %d\n", MAXMOVES, foundmoveno);
			for (struct boardlist* b  = boardlist; b; b=b->next)
				if (b->moveno == foundmoveno) 
					printf ("Resource %d for move %d\n", b->resource, MAXMOVES);
			break;
		}

	} while(1);

	// Cleanup
	while (boardlist) {
		struct boardlist* del = boardlist;
		boardlist = boardlist->next;
		free(del->board);
		free(del);
	}
	free(board);
	return 0;
}
