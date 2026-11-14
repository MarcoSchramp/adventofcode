#include "marco.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// We are working in a 3D model
#define DIMENSIONS 3
typedef long point[DIMENSIONS];

// Where is the bot and what is his range
struct bot {
	struct bot* next;
	point x;
	long range;
};

// A cube is the area of interest
//  It's a cube with an origin which extends for a distance <range> positive directions
// Count is the number of bots that reach inside the cube from any direction
// so { NULL, { 10, 10, 10}, 5 , 10 } means 
// last cube in the list (next = NULL)
// a cube from (10,10,10) to (15,15,15) (exclusive!)
// with 10 bots that can reach the cube
struct cube {
	struct cube* next;
	point origin;
	long range;
	int count;
};

// A useful constant
static point origin = {0,0,0};

// Just read the file, it has a simple structure
// Returns the list of bots
struct bot* readbotlist(void)
{
	struct bot* botlist = NULL;

	// That should be long enough
	char line[1000];

	while (fgets(line, sizeof line, stdin) != NULL) {
		long x;
		long y;
		long z;
		long range;
		if(sscanf(line, "pos=<%ld,%ld,%ld>, r=%ld", &x, &y, &z, &range) != 4) {
			fprintf (stderr, "Invalid input\n");
			exit (EXIT_FAILURE);
		}

		struct bot* bot = malloc (sizeof *bot);
		if (!bot) {
			fprintf(stderr, "Out of memory\n");
			exit (EXIT_FAILURE);
		}
		bot->x[0] = x;
		bot->x[1] = y;
		bot->x[2] = z;
		bot->range = range;
		bot->next = botlist;
		botlist = bot;

	}
	return botlist;
}
	

// Function that calculates the manhattan distance between 2 points
long distance(point left, point right)
{

	long d = 0;
	for (int i = 0; i < DIMENSIONS; i++)
		d += labs(left[i] - right[i]);
	return d;

}

// Add new cube to the cube list
struct cube* addcube(struct cube* cubelist, long x, long y, long z, long range)
{
	struct cube* cube = malloc (sizeof *cube);
	if (!cube) {
		fprintf(stderr, "Out of memory\n");
		exit (EXIT_FAILURE);
	}
	
	cube->origin[0] = x;
	cube->origin[1] = y;
	cube->origin[2] = z;

	cube->range= range;
	cube->next = cubelist;
	cube->count = -1;
	return cube;
}

// Split the cube in 8 cubes
// The splitter assumes that the original cube range is even (which is true,
// because the initial range is actually a power of 2
// So we can split all ranges until they have a range distance of 1
struct cube* splitcube(struct cube* r)
{
	long newrange = r->range >> 1;
	// split in 8
	struct cube *cubelist = NULL;
	cubelist = addcube(cubelist, r->origin[0]           , r->origin[1]           , r->origin[2]           , newrange);
	cubelist = addcube(cubelist, r->origin[0]           , r->origin[1]           , r->origin[2] + newrange, newrange);
	cubelist = addcube(cubelist, r->origin[0]           , r->origin[1] + newrange, r->origin[2]           , newrange);
	cubelist = addcube(cubelist, r->origin[0]           , r->origin[1] + newrange, r->origin[2] + newrange, newrange);
	cubelist = addcube(cubelist, r->origin[0] + newrange, r->origin[1]           , r->origin[2]           , newrange);
	cubelist = addcube(cubelist, r->origin[0] + newrange, r->origin[1]           , r->origin[2] + newrange, newrange);
	cubelist = addcube(cubelist, r->origin[0] + newrange, r->origin[1] + newrange, r->origin[2]           , newrange);
	cubelist = addcube(cubelist, r->origin[0] + newrange, r->origin[1] + newrange, r->origin[2] + newrange, newrange);
	return cubelist;
	
}

// Project a point on the sides of a cube and set nearest to a point in the cube that
// is nearest to point pos.
// When pos is outside range r, then it sets a point on the side of
// the cube. When pos is inside the cube, it nearest = pos.
void project(struct cube* r, point pos, point nearest)
{
	for (int i = 0; i < DIMENSIONS; i++) {
		if (pos[i] > r->origin[i] + r->range - 1) {
			nearest[i] = r->origin[i] + r->range - 1;
		}
		else if (pos[i] >= r->origin[i])
			nearest[i] = pos[i];
		else {
			nearest[i] = r->origin[i];
		}
	}
}

// Count the bots that can reach the cube
int countbots(struct cube* r, struct bot* botlist)
{
	int count = 0;
	for (struct bot* bot = botlist; bot ; bot=bot->next) {

		// Find the nearest point in the cube to the bot
		point nearest;
		project(r, bot->x, nearest);

		// Calculate distance from bot to surface
		long d = distance(bot->x, nearest);
	
		// Count the bot in range when the bot is inside the cube
		// or when the nearest point inside the cube is in range of the bot
		count += d <= bot->range;
	}
	return count;
		

}

// Set the counter on the cube objects
struct cube* countcubelist(struct cube* cubelist, struct bot* botlist)
{
	for (struct cube* cube = cubelist; cube; cube = cube->next) {
		cube->count = countbots(cube, botlist);
	}
	return cubelist;
}

// This function is the comparator for the list: must return 1 to sort left before right
// Sort order:
// 1) Number of bots in reach
// 2) Least manhattan distance to origin
int cube_cmp(struct cube* left, struct cube* right)
{
	if (left->count > right->count) return 1;
	if (left->count < right->count) return 0;
	point leftdim;
	point rightdim;
	project(left, origin, leftdim);
	project(right, origin, rightdim);
	long left_d = distance(leftdim, origin);
	long right_d = distance(rightdim, origin);
	return right_d >= left_d;
}
	

// define cube_sortlist and cube_mergelist for struct cube, using cube_cmp as comparator
MERGESORT(cube, struct cube, cube_cmp)

// Takes the cube from the list, splits it, counts all
// bots for each cube and then puts all split cubes in
// the sorted list again --> All ranges keep covering the entire
// initial area
struct cube* step(struct cube* cubelist, struct bot* botlist)
{
	// Remove the top element from the sorted list 
	// It has most bots in reach, so this is either our candidate or it must
	// split, When many cubes have the same number of bots, then the one
	// nearest to origin is split first.
	struct cube* top = cubelist;
	cubelist = cubelist->next;

	// Split the top element into smaller areas
	struct cube* split = splitcube(top);

	// Count the number of bots that are in range of the small cube
	split = countcubelist(split, botlist);
	
	// Sort the split list
	split = cube_sortlist(split);

	// merge two sorted lists together
	cubelist = cube_mergelist(cubelist, split);

	// Free removed item
	free(top);

	// return the start of the list
	return cubelist;
}

// Here we go
int main(void)
{
	// Read the bots
	struct bot* botlist = readbotlist();
	if (!botlist) {
		fprintf (stderr, "Empty bot list in input\n");
		return EXIT_FAILURE;
	}
	

	// Determine the area to search
	// Minimum search area includes origin
	point min = { 0, 0, 0 };
	point max = { 0, 0, 0 };
	for (struct bot* bot = botlist; bot ; bot=bot->next) {
		for (int i = 0; i < DIMENSIONS; i++) {
			if (min[i] > bot->x[i]) min[i] = bot->x[i];
			if (max[i] < bot->x[i]) max[i] = bot->x[i];
		}
	}

	// Find the largest axis
	long r = 0;
	for (int i = 0; i < DIMENSIONS; i++)
		r = max[i] - min[i] + 1 > r ? max[i] - min[i] + 1 : r;

	// Find the power of 2 that is larger than the maximum distance
	// This allows for easy cube splitting later
	long r1 = 1;
	while (r1 < r)
		r1 <<= 1;

	// Setup the initial range
	struct cube* cubelist = addcube(NULL, min[0], min[1], min[2], r1);
	
	// Repeat until the first element has range 1 (minimal cube size)
	while (cubelist->range > 1) {
		// Keep splitting the first element in the queue
		cubelist = step(cubelist, botlist);

	}
	
	// The sorting order is (1) number of bot in reach of cube and (2) distance to origin
	// This implies that the first item:
	// - has the highest number of bots (higher or equal to all other cubes)
	// - is nearest to origin
	// - has range of 1 (exit clause of previous loop) --> smallest cube possible


	// So we print the output by printing the first element in the list
	printf ("Location = %ld,%ld,%ld with manhattan distance %ld\n",
		cubelist->origin[0], 
		cubelist->origin[1], 
		cubelist->origin[2],
		distance(cubelist->origin, origin));

	// Cleanup the mess
	while (cubelist) {
		struct cube* del = cubelist;
		cubelist= cubelist->next;
		free(del);
	}

	while (botlist) {
		struct bot* del = botlist;
		botlist= botlist->next;
		free(del);
	}

	return 0;
}


