#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#if 1
#define TARGET_X 14
#define TARGET_Y 778
#define DEPTH 11541
#else
#define TARGET_X 10
#define TARGET_Y 10
#define DEPTH 510
#endif

#define MAX_X (TARGET_X + 50)
#define MAX_Y (TARGET_Y + 50)


long geoindex[MAX_X][MAX_Y];
long erosionlevel[MAX_X][MAX_Y];
long cavetype[MAX_X][MAX_Y];

#define CAVETYPE_ROCK	0
#define CAVETYPE_WET	1
#define CAVETYPE_NARROW	2

#define GEAR_NEITHER 0
#define GEAR_CLIMBGEAR 1
#define GEAR_TORCH 2
#define GEAR_MAX 3

long calcerosion(long geoindex)
{
	return (geoindex + DEPTH) % 20183;
}

void fillmap()
{
	geoindex[0][0] = 0;
	erosionlevel[0][0] = calcerosion(geoindex[0][0]);
	cavetype[0][0] = erosionlevel[0][0] % 3;

	for (int x = 1; x < MAX_X; x++) {
		geoindex[x][0] = x * 16807;
		erosionlevel[x][0] = calcerosion(geoindex[x][0]);
		cavetype[x][0] = erosionlevel[x][0] % 3;
	}
	for (int y = 1; y < MAX_Y; y++) {
		geoindex[0][y] = y * 48271;
		erosionlevel[0][y] = calcerosion(geoindex[0][y]);
		cavetype[0][y] = erosionlevel[0][y] % 3;
	}

	for (int x = 1; x < MAX_X; x++)
		for (int y = 1; y < MAX_Y; y++) {
			if (x == TARGET_X && y == TARGET_Y)
				geoindex[TARGET_X][TARGET_Y] = 0;
			else
				geoindex[x][y] = erosionlevel[x-1][y]*erosionlevel[x][y-1] ; 
			erosionlevel[x][y] = calcerosion(geoindex[x][y]);
			cavetype[x][y] = erosionlevel[x][y] % 3;
	}
}

void printcavetypemap()
{
	for (int y = 0 ; y  < MAX_Y; y++) {
		for (int x = 0 ; x  < MAX_X; x++) {
			switch(cavetype[x][y]) {
			case 0 : putchar('.'); break;
			case 1 : putchar('='); break;
			case 2 : putchar('|'); break;
			}
		}
		putchar('\n');
	}
}


struct positionqueue {
	int x;
	int y;
	int gear;
	int elapsedtime;
	struct positionqueue* prev;
};

struct positionqueue* first = NULL;
struct positionqueue* last = NULL;

int dijkstramap[GEAR_MAX][MAX_X][MAX_Y];

void enqueueposition (int x, int y, int gear, int elapsedtime)
{
	struct positionqueue* new = malloc(sizeof *new);
	new->x = x;
	new->y = y;
	new->gear = gear;
	new->elapsedtime = elapsedtime;
	new->prev = NULL;
	if (first)
		first->prev = new;
	first = new;
	if (!last)
		last = first;
}

struct positionqueue* dequeueposition()
{
	struct positionqueue *del = last;
	if (del) {
		last = del->prev;
		if (last == NULL)
			first = NULL;
	}
	return del;
}

void initthedijkstra()
{
	for (int level = 0; level < 3; level++)
		for (int x = 0; x < MAX_X; x++)
			for (int y = 0; y < MAX_Y; y++)
				dijkstramap[level][x][y] = INT_MAX;
}


// Fill the entire grid with elapsed time using dijksta's algorithm
void dothedijkstra()
{
	struct positionqueue *position;
	while ((position = dequeueposition()) != NULL) {
		int x = position->x;
		int y = position->y;
		int gear = position->gear;
		int elapsedtime = position->elapsedtime;
		free(position);

		// First some range checks
		if (x < 0) continue;
		if (y < 0) continue;
		if (x >= MAX_X) continue;
		if (y >= MAX_Y) continue;

		// Check if gear matches environment
		if (cavetype[x][y] == CAVETYPE_ROCK && gear == GEAR_NEITHER) continue;
		if (cavetype[x][y] == CAVETYPE_WET && gear == GEAR_TORCH) continue;
		if (cavetype[x][y] == CAVETYPE_NARROW && gear == GEAR_CLIMBGEAR) continue;

		// Now let's check is some other already evaluated path is shorter, 
		if (dijkstramap[gear][x][y] <= elapsedtime) continue;

		// Now set the better time!
		dijkstramap[gear][x][y] = elapsedtime;

		// Enqueue next positions to be evaluated
		enqueueposition(x-1, y, gear, elapsedtime + 1);
		enqueueposition(x+1, y, gear, elapsedtime + 1);
		enqueueposition(x, y-1, gear, elapsedtime + 1);
		enqueueposition(x, y+1, gear, elapsedtime + 1);

		// We don't need to enqueue steps with the same gear as we have
		if (gear != GEAR_NEITHER) enqueueposition(x, y, GEAR_NEITHER, elapsedtime + 7);
		if (gear != GEAR_CLIMBGEAR) enqueueposition(x, y, GEAR_CLIMBGEAR, elapsedtime + 7);
		if (gear != GEAR_TORCH) enqueueposition(x, y, GEAR_TORCH, elapsedtime + 7);
	}
}
	
int main()
{
	fillmap();
	initthedijkstra();
	printf ("Init done\n");
	enqueueposition(0, 0, GEAR_TORCH, 0);
	printf ("Position enqueued\n");
	dothedijkstra();
	printf ("Fastest time to reach target is %d\n", dijkstramap[GEAR_TORCH][TARGET_X][TARGET_Y]);
	return 0;
}
