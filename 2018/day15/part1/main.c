#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>


#define GRID_MAXX 100
#define GRID_MAXY 100

#define WALL	'#'
#define ELF	'E'
#define GOBLIN	'G'
#define SPACE	'.'

struct unit {	
	int x;
	int y;
	int type;
	int hitpoints;
	int attackpower;
	int distance;
	int reachable;
	int movedinround; // to prevent double moves
	int shortpath;
};

typedef struct unit gridarray[GRID_MAXX][GRID_MAXY];
gridarray grid;
int grid_maxx;
int grid_maxy;

void printgrid()
{
	for (int y = 0; y < grid_maxy; y++) {
		printf ("%2d ", y);
		for (int x = 0; grid[x][y].type; x++)
			putchar(grid[x][y].type);
		for (int x = 0; x < grid_maxx; x++)
			if (grid[x][y].type  == ELF || grid[x][y].type == GOBLIN)
				printf (" (%d)", grid[x][y].hitpoints);
		printf ("\n");
	}
	printf ("------------------------\n");
}

void printdistancegrid()
{
	printf ("------------------------\n");
	for (int y = 0; y < grid_maxy; y++) {
		if (!grid[0][y].type) continue;
		for (int x = 0; x < grid_maxx; x++)
			if (grid[x][y].type)
				printf ("%2d ", grid[x][y].distance);
		printf ("\n");
	}
	printf ("------------------------\n");
}

void printbacktrack()
{
	for (int y = 0; y < grid_maxy; y++) {
		if (!grid[0][y].type) continue;
		for (int x = 0; x < grid_maxx; x++)
			if (grid[x][y].type)
				putchar(grid[x][y].shortpath ? 'X' : '.');
		printf ("\n");
	}
}


// return 1 in case of succesful attack, 0 otherwise;
// Assumes x and y are not on the edge of the grid
int attack(int x, int y)
{
	struct unit* neighbour = NULL;
	int oppositetype = grid[x][y].type == ELF ? GOBLIN : ELF;
	if (grid[x][y-1].type == oppositetype)
		neighbour = &grid[x][y-1];
	if (grid[x-1][y].type == oppositetype && (!neighbour || neighbour->hitpoints > grid[x-1][y].hitpoints))
		neighbour = &grid[x-1][y];
	if (grid[x+1][y].type == oppositetype && (!neighbour || neighbour->hitpoints > grid[x+1][y].hitpoints))
		neighbour = &grid[x+1][y];
	if (grid[x][y+1].type == oppositetype && (!neighbour || neighbour->hitpoints > grid[x][y+1].hitpoints))
		neighbour = &grid[x][y+1];
	if (neighbour) {
		// printf ("Attack from %d, %d on %d, %d\n", x, y, neighbour->x, neighbour->y);
		neighbour->hitpoints -= grid[x][y].attackpower;

		if (neighbour->hitpoints <= 0)
			// Put a space in place, unit dies
			neighbour->type = SPACE;
		return 1;
	}
	return 0;
}

void filldistancegrid(int x_in, int y_in)
{
	// clear distance grid
	for (int x = 0; x < grid_maxx; x++) 
		for (int y = 0; y < grid_maxy; y++) {
			grid[x][y].distance = 0;
			grid[x][y].shortpath = 0;
			grid[x][y].reachable = 0;
		}

	// Mark all reachable fields with a distance
	grid[x_in][y_in].distance = 1;
	int found;
	int level = 1;
	do  {
		found = 0;
		for (int y = 0; y < grid_maxy; y++)
			for (int x = 0; x < grid_maxx; x++) 
				if (grid[x][y].distance ==  level &&  (grid[x][y].type == SPACE || (x == x_in && y == y_in))) {
					if (x > 0 && grid[x-1][y].type == SPACE && grid[x-1][y].distance == 0) {grid[x-1][y].distance = level+1; found = 1; }
					if (x < grid_maxx - 1 && grid[x+1][y].type == SPACE && grid[x+1][y].distance == 0) {grid[x+1][y].distance = level+1; found = 1; }
					if (y > 0 && grid[x][y-1].type == SPACE && grid[x][y-1].distance == 0) {grid[x][y-1].distance = level+1; found = 1; }
					if (y < grid_maxy - 1 && grid[x][y+1].type == SPACE && grid[x][y+1].distance == 0) {grid[x][y+1].distance = level+1; found = 1; }
				}
		level++;
	} while (found);
}

struct unit* findnearest(int type, int currentx, int currenty)
{
	struct unit* found = NULL;
	// Mark all neighbour fields
	for (int y = 0; y < grid_maxy; y++) 
		for (int x = 0; x < grid_maxx; x++) {
			if (x == currentx && y == currenty) continue;
			if (grid[x][y].type == type) {
				grid[x-1][y].reachable = 1;
				grid[x+1][y].reachable = 1;
				grid[x][y-1].reachable = 1;
				grid[x][y+1].reachable = 1;
			}
		}
	// Order of this for-loop is important --> reading order
	// therefore first suitable found remains
	for (int y = 0; y < grid_maxy; y++) 
		for (int x = 0; x < grid_maxx; x++) {
			if (x == currentx && y == currenty) continue;
			if (grid[x][y].type == SPACE && grid[x][y].reachable && grid[x][y].distance > 0 && (!found || grid[x][y].distance < found->distance))
				found = &grid[x][y];
		}
	return found;
}

void backtrack(int x, int y)
{
	if (grid[x][y].shortpath) return; 
	if (grid[x][y].distance == 1) return;
	grid[x][y].shortpath = 1;
	if (grid[x][y].distance == grid[x-1][y].distance + 1 && grid[x-1][y].type == SPACE) backtrack(x-1, y);
	if (grid[x][y].distance == grid[x+1][y].distance + 1 && grid[x+1][y].type == SPACE) backtrack(x+1, y);
	if (grid[x][y].distance == grid[x][y-1].distance + 1 && grid[x][y-1].type == SPACE) backtrack(x, y-1);
	if (grid[x][y].distance == grid[x][y+1].distance + 1 && grid[x][y+1].type == SPACE) backtrack(x, y+1);
}

struct unit* finddirection(int x, int y) 
{
	if (grid[x][y - 1].shortpath) return &grid[x][y - 1];
	if (grid[x - 1][y].shortpath) return &grid[x - 1][y];
	if (grid[x + 1][y].shortpath) return &grid[x + 1][y];
	if (grid[x][y + 1].shortpath) return &grid[x][y + 1];
	// Should not happen
	printf ("Cannot find direction!\n");
	return NULL;
}

int count(int type)
{
	int itemcount = 0;

	for (int y = 0; y < grid_maxy; y++)
		for (int x = 0; x < grid_maxx; x++) 
			itemcount += grid[x][y].type == type ? grid[x][y].hitpoints : 0;
	return itemcount;
}

int playround(int round)
{
	for (int y = 0; y < grid_maxy; y++) {
		for (int x = 0; x < grid_maxx; x++) {
			// If this is true, then this element has moved in this round and cannot move/attack again
			if (grid[x][y].movedinround == round) continue;
			switch(grid[x][y].type) {
				case ELF:
					// FALL THROUGH
				case GOBLIN:
					// printgrid();
					if (!count(grid[x][y].type == ELF ? GOBLIN : ELF))
						return 0;
					if (!attack(x,y)) {
						// printf ("Start (%d, %d) --> %c\n", x,y, grid[x][y].type);
						filldistancegrid(x, y);
						printdistancegrid();
						struct unit* nearest = findnearest(grid[x][y].type == ELF ? GOBLIN : ELF, x, y); // This is the target field!	
						if (nearest) {
							printf ("Start (%d, %d) --> %c ", x,y, grid[x][y].type);
							printf ("Nearest at %d, %d\n", nearest->x, nearest->y);
							backtrack(nearest->x, nearest->y);
							// printf ("After backtrack\n");
							// printbacktrack();
							struct unit* direction = finddirection(x,y);
							if (direction) {
								// printf ("Move from %d, %d to %d, %d\n", x, y, direction->x, direction->y);
								direction->type = grid[x][y].type;
								direction->hitpoints = grid[x][y].hitpoints;
								direction->attackpower = grid[x][y].attackpower;
								direction->movedinround = round;
								// Leave space behind
								grid[x][y].type = SPACE;
								// moved try attack again!
								attack(direction->x,direction->y);
							}
						}
					}
					break;
				case WALL:
					// FALL THROUGH
				case SPACE:
					// FALL THROUGH
				default:
					break;
			}
		}
	}
	return 1;
}


int main(int argc, char* argv[])
{
	int lineno =0 ;
	memset (grid, 0, sizeof grid);


	char line[GRID_MAXX];

	// The space is closed by walls, so the newline is always outside of space, so this will not be processed later
	while (fgets(line, sizeof line, stdin) != NULL) {
		for (char *c = line; *c && *c != '\n'; c++) {
			grid[c-line][lineno].type = *c;
			grid[c-line][lineno].hitpoints = 200;
			grid[c-line][lineno].attackpower = 3;
			grid[c-line][lineno].x = c-line;
			grid[c-line][lineno].y = lineno;
			if ((c-line + 1) > grid_maxx ) grid_maxx= c - line + 1;
		}
		lineno++;
	}
	grid_maxy = lineno;

	int elfcount;
	int goblincount;
	int rounds = 0;
	printgrid();
	printf ("End of round %d\n", rounds);
	do {
		if (!playround(rounds+1))
			break;
		// Only increase when full!
		rounds++;

		elfcount = count(ELF);
		goblincount = count(GOBLIN);
		printf ("End of round %d\n", rounds);
		printgrid();
	} while (elfcount && goblincount);
	elfcount = count(ELF);
	goblincount = count(GOBLIN);
	printgrid();
	printf("%d rounds elfcount: %d\ngoblincount %d\nscore= %d\n", rounds, elfcount, goblincount, elfcount ? elfcount*rounds : goblincount*rounds);

	return 0;
}
