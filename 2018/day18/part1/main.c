
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXX 128
#define MAXY 128

#define SPACE '.'
#define TREE '|'
#define LUMBER '#'

typedef char boardtype[MAXY][MAXX+1]; // MAX+1 to accomodate for terminating 0
int maxx = 0;
int maxy = 0;

boardtype* loadboard()
{
	boardtype* board = malloc(sizeof *board);
	char line[MAXX + 10];
	while (fgets(line, sizeof line, stdin) != NULL) {
		if (strlen(line) >= MAXX) {
			printf ("Line to long\n");
			exit(-1);
		}
		if (maxy >= MAXY) {
			printf ("To many lines\n");
			exit(-1);
		}
		char* firstpart = strtok(line, "\n");
		strcpy((*board)[maxy++], firstpart);
		if (strlen(firstpart) > maxx)
			maxx = strlen(firstpart);
	}
	return board;
}

void printboard(boardtype* board)
{
	for (int y = 0; y < maxy; y++)
		printf ("%s\n", (*board)[y]);
	printf ("------------------------------------------\n");
}

boardtype* nextgen(boardtype* in)
{
	boardtype treecount;
	boardtype lumbercount;
	memset(treecount, 0, sizeof treecount);	
	memset(lumbercount, 0, sizeof treecount);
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

	

int main()
{
	boardtype* board = loadboard();
	printboard(board);
	for (int i = 0; i < 10; i++) {
		boardtype* next = nextgen(board);
		printboard(next);
		free(board);
		board = next;
	}
	int lumbercount = count(board, LUMBER);
	int treecount = count(board, TREE);
	free(board);
	printf ("resource value = %d * %d = %d\n", lumbercount, treecount, treecount*lumbercount);
	return 0;
}
