#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Maximum grid size to be processed
#define GRID_MAXX 100
#define GRID_MAXY 100

// Enumeration of types of units, use charactes as found in file
#define WALL	'#'
#define ELF	'E'
#define GOBLIN	'G'
#define SPACE	'.'


struct unit {	
	// Each unit knows its position (just for ease of use)
	int x;
	int y;
	// What's on this position? WALL, ELF, GOBLIN or SPACE
	int type;
	// When there's a GOBLIN or ELF on this unit, this is the number of remaining hitpoints
	int hitpoints;
	// When there's a GOBLIN or ELF on this unit, this is the attack power
	int attackpower;

	// When making the distance table of a specific GOBLIN or ELF, this is the number of steps away.
	// The center GOBLIN/ELF has a distance of 1 , unreachable locations have distance 0
	int distance;

	// This flag is set to identify the reachable neighbour fields of a reachable ELF/GOBLIN
	int reachable;

	// This flag set set when a nearest destination has been found (based on reachable)
	// to identify the paths that can be walked to this destination. There may be multiple
	// paths. Only when all paths are known, the system can decide which shortest path to follow.
	int shortpath;

	// This flag is set to prevent double moves. Because when addressing the grid in reading order,
	// the ELFGOBLIN may have reached that position by moving right or down in the same round.
	int movedinround; // to prevent double moves
};

typedef struct unit gridarray[GRID_MAXX][GRID_MAXY];

// This is the active grid where the simulation is played
gridarray grid;

// This is the grid that is read from the file. This allows for "reset" of the simulation
// to the start position
gridarray startgrid;

// Limits of the actual used grid.
int grid_maxx;
int grid_maxy;

// return 1 in case of succesful attack, 0 otherwise;
// Assumes x and y are not on the edge of the grid
// Attach order in case of many neighbouring opponents 
// 1) Lowest hitpoints
// 2) In case of equal hitpoints, reading order
// Hitpoints are reduced by attack power
// When the hitpoints go below zero, opponent dies and position becomes free space
// Returns 1 in case of succesful attack, 0 if no attack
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


// Clear all flags needed for determining the move direction
void cleardistances()
{
	for (int x = 0; x < grid_maxx; x++) 
		for (int y = 0; y < grid_maxy; y++) {
			grid[x][y].distance = 0;
			grid[x][y].shortpath = 0;
			grid[x][y].reachable = 0;
		}
}

// Fill the distance attribute on fields
// Only fill the SPACE fields  --> Filling stops at WALL, ELF and GOBLIN. This ensures that 
// when ELF or GOBLIN block access through a small channel or surrounded opponent
// Assumes border of field is WALL
// 1 = center from where distance is calculated. (where current GOBLIN/ELF is)
// By Sweeping the board repeatedly there is no need to deal with direction
void filldistancegrid(int x_in, int y_in)
{
	// Mark all reachable fields with a distance
	grid[x_in][y_in].distance = 1;
	int found;
	int level = 1;
	do  {
		found = 0;
		// Sweep entire board
		for (int y = 1; y < grid_maxy - 1; y++)
			for (int x = 1; x < grid_maxx - 1; x++) 
				if (grid[x][y].distance ==  level &&  (grid[x][y].type == SPACE || (x == x_in && y == y_in))) {
					// Mark neighbouring cells with distance (only when distance has not been set before)
					if (grid[x-1][y].type == SPACE && grid[x-1][y].distance == 0) {grid[x-1][y].distance = level+1; found = 1; }
					if (grid[x+1][y].type == SPACE && grid[x+1][y].distance == 0) {grid[x+1][y].distance = level+1; found = 1; }
					if (grid[x][y-1].type == SPACE && grid[x][y-1].distance == 0) {grid[x][y-1].distance = level+1; found = 1; }
					if (grid[x][y+1].type == SPACE && grid[x][y+1].distance == 0) {grid[x][y+1].distance = level+1; found = 1; }
				}
		level++;
	} while (found);
}

// Find the nearest reachable neighbouring cell of an opponent
struct unit* findnearest(int type, int currentx, int currenty)
{
	// Mark all neighbour fields of opponents (doesn't matter where they are)
	for (int y = 0; y < grid_maxy; y++) 
		for (int x = 0; x < grid_maxx; x++) {
			if (x == currentx && y == currenty) continue; // Don't put markings for moving unit
			if (grid[x][y].type == type) {
				grid[x-1][y].reachable = 1;
				grid[x+1][y].reachable = 1;
				grid[x][y-1].reachable = 1;
				grid[x][y+1].reachable = 1;
			}
		}

	// Order of this for-loop is important --> reading order
	// therefore first suitable found remains

	// Find the unit which has the lowest distance and is marked with the reachable flag.
	struct unit* found = NULL;
	for (int y = 0; y < grid_maxy; y++) 
		for (int x = 0; x < grid_maxx; x++) {
			if (x == currentx && y == currenty) continue;
			if (grid[x][y].type == SPACE && grid[x][y].reachable && grid[x][y].distance > 0 && (!found || grid[x][y].distance < found->distance))
				found = &grid[x][y];
		}
	return found;
}


// Mark the cells with shortest path: start from destination (high distance)
// Use recursion to find the previous step (distance one less)
// Distance = 1 --> end of path
// Use shortpath marker to detected if marked before, then skip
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


// Look around the attacker. Find in reading direction the cell that is marked with shortpath
// returns the target cell to move to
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

// Count ELF or GOBLIN items in a grid
int count(int type)
{
	int itemcount = 0;

	for (int y = 0; y < grid_maxy; y++)
		for (int x = 0; x < grid_maxx; x++) 
			itemcount += grid[x][y].type == type;
	return itemcount;
}

// Sum hitcount of ELF or GOBLIN items in a grid
int hitcountcount(int type)
{
	int itemcount = 0;

	for (int y = 0; y < grid_maxy; y++)
		for (int x = 0; x < grid_maxx; x++) 
			itemcount += grid[x][y].type == type ? grid[x][y].hitpoints :0;
	return itemcount;
}

// Set the attack power for ELF
void setattackpower(int power)
{
	for (int y = 0; y < grid_maxy; y++)
		for (int x = 0; x < grid_maxx; x++) 
			if (grid[x][y].type == ELF)
				grid[x][y].attackpower = power;
}

// Play round of simulation
// Return 0 when the round is not completed
int playround(int round)
{
	// Process items in reading order
	for (int y = 0; y < grid_maxy; y++) {
		for (int x = 0; x < grid_maxx; x++) {
			// If this is true, then this element has moved in this round and cannot move/attack again
			if (grid[x][y].movedinround == round) continue;

			// Nothing to do for a WALL
			if(grid[x][y].type == WALL) continue;
			if(grid[x][y].type == SPACE) continue;

			// Stop if there are no remaining opponents
			if (!count(grid[x][y].type == ELF ? GOBLIN : ELF))
				return 0;

			// Attack first
			if (!attack(x,y)) {
				// When attack fails, try to move

				// Clear all attributes needed to determine move
				cleardistances();

				// Fill distances from current unit
				filldistancegrid(x, y);

				// Find the nearest empty grid according to rules 
				struct unit* nearest = findnearest(grid[x][y].type == ELF ? GOBLIN : ELF, x, y);

				// When no nearest can be found (e.g. all opponents enclosed or not accessible through
				// narrow channel, then stop
				if (nearest) {
					// Mark the shortest paths (may be more than one)
					backtrack(nearest->x, nearest->y);

					// Select the next cell to move to
					struct unit* direction = finddirection(x,y);

					// In theory, because there is a nearest, the must be a path
					// If there is a path, then there must be direction to choose from
					// So this test is really redundant
					if (direction) {
						// Move all attributes to the target cell
						direction->type = grid[x][y].type;
						direction->hitpoints = grid[x][y].hitpoints;
						direction->attackpower = grid[x][y].attackpower;

						// Mark that this unit has been moved in this round by setting the round number
						direction->movedinround = round;

						// Leave space behind
						grid[x][y].type = SPACE;

						// moved try attack again! We don't care about the result
						attack(direction->x,direction->y);
					}
				}
			}
		}
	}

	// When exiting here, then a round is completed
	return 1;
}


int main(int argc, char* argv[])
{
	int lineno =0 ;

	// clear this simulation grid
	memset (startgrid, 0, sizeof startgrid);


	// Assume a buffer big enough to hold a line
	char line[GRID_MAXX];

	// Read line
	while (fgets(line, sizeof line, stdin) != NULL) {
		// Process line until \n or \0 (whatever comes first)
		for (char *c = line; *c && *c != '\n'; c++) {
			// Setup a unit
			startgrid[c-line][lineno].x = c-line;
			startgrid[c-line][lineno].y = lineno;
			startgrid[c-line][lineno].type = *c;
	
			// These are only relevant for ELF and GOBLIN, but when setting these
			// for other cells, these will be ignored in the simulation
			startgrid[c-line][lineno].hitpoints = 200;
			startgrid[c-line][lineno].attackpower = 3;
			if ((c-line + 1) > grid_maxx ) grid_maxx= c - line + 1;
		}
		lineno++;
	}
	grid_maxy = lineno;

	// grid_maxx and grid_maxy are setup based on input

	// Some counters that are filled during the round
	int elfhitcount;
	int elfcount;
	int initelfcount;
	int goblinhitcount;

	// We start are round 0
	int rounds = 0;
	
	
	// Count the initial number of elves once
	memcpy (grid, startgrid, sizeof grid);
	initelfcount = count(ELF);

	// The simulation starts with elf power of 4
	int elfpower = 4;

	do {
		// Refresh grid
		memcpy (grid, startgrid, sizeof grid);

		// Update attack power (and increase for next round)
		setattackpower(elfpower++);

		// Reset counter for number of full rounds
		rounds = 0;
	

		// Play the simulation
		do {
			if (playround(rounds+1))
				// Only increase when full round played
				rounds++;


			// Sum the remain hitcounts of ELF and GOBLIN
			elfhitcount = hitcountcount(ELF);
			goblinhitcount = hitcountcount(GOBLIN);

			// Stop simulation when one of these is zero --> No more opponents
		} while (elfhitcount && goblinhitcount);

		// Count the remaining elfs
		elfcount = count(ELF);

		// Check to see that no elves die
	} while (elfcount != initelfcount);

	printf("%d rounds elfcount: %d\ngoblincount %d\nscore= %d\n", rounds, elfhitcount, goblinhitcount, elfhitcount ? elfhitcount*rounds : goblinhitcount*rounds);

	return 0;
}
