
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

struct wall {
	int x1, y1, x2, y2; 
};

struct walllist {
	struct wall* wall;
	struct walllist* next;
};

struct walllist* walllist = NULL;


void readwalllist()
{
	// Excersise has short lines, no read protection here
	char line[1000];
	while (fgets(line, sizeof line, stdin) != NULL) {
		char dim1;
		char dim2;
		int v1;
		int from;
		int to;
		if (sscanf(line, "%c=%d, %c=%d..%d", &dim1, &v1, &dim2,&from, &to) == 5) {
			struct wall *wall = malloc(sizeof *wall);
			if (dim1 == 'x') {
				wall->x1 = wall->x2 = v1;
				wall->y1 = from < to ? from : to;
				wall->y2 = from >= to ? from : to;
			}
			else {
				// assume 'y'
				wall->y1 = wall->y2 = v1;
				wall->x1 = from < to ? from : to;
				wall->x2 = from >= to ? from : to;
			}

			struct walllist* newwalllist = malloc(sizeof *newwalllist);
			newwalllist->wall = wall;
			newwalllist->next = walllist;
			walllist = newwalllist;
		}
	}
}

int maxx = 0;
int minx = INT_MAX;
int maxy = 0;
int miny = INT_MAX;
char** wallgrid;

void buildwallgrid ()
{
	// establish size
	for (struct walllist *w = walllist; w; w= w->next) {
		minx = minx > w->wall->x1 ? w->wall->x1 : minx;
		maxx = maxx < w->wall->x2 ? w->wall->x2 : maxx;
		miny = miny > w->wall->y1 ? w->wall->y1 : miny;
		maxy = maxy < w->wall->y2 ? w->wall->y2 : maxy;
	}



	// the grid must also be able to draw on the line with maxx
	// so the grid maxx must be 1 wider (otherwise we'll draw 
	// out of buffer
	maxx ++;
	maxy ++;

	// And one more wider in case the spill-over is on the right side of a box
	maxx ++;

	wallgrid = malloc (maxx * sizeof *wallgrid);

	for (int x = 0 ; x < maxx; x++) {
		wallgrid[x] = malloc(maxy * sizeof **wallgrid );
		memset(wallgrid[x], ' ', maxy * sizeof **wallgrid);
	}
	
	// Memory allocated

	for (struct walllist *w = walllist; w; w= w->next) 
		for (int x = w->wall->x1 ; x <= w->wall->x2; x++)
			for (int y = w->wall->y1 ; y <= w->wall->y2; y++)
				wallgrid[x][y] = '#';
}

struct stream {
	int x;
	int y;
};

struct streamlist {
	struct stream* stream;
	struct streamlist* next;
};

struct streamlist * streamlist;

void addstream(int x, int y)
{
	struct stream* newstream = malloc (sizeof *newstream);
	newstream->x = x;
	newstream->y = y;

	struct streamlist* newstreamlist = malloc (sizeof *newstreamlist);
	newstreamlist->stream = newstream;
	newstreamlist->next = streamlist;
	streamlist = newstreamlist;
}

void playstream(struct stream* stream)
{
	int done = 0;

	// Test if already sunk
	if (wallgrid[stream->x][stream->y] == '~')
		return;

	// Fall until we hit bottom or water
	do {
		switch (wallgrid[stream->x][stream->y + 1]) {
			case ' ': 
				// No wall or water, drow down even more
				stream->y++;
				wallgrid[stream->x][stream->y] = '|';
				if (stream->y == maxy - 1) {
					// beyond deepest item --> Stop this stream
					return ;
				}
				break;
			case '#':
			case '~':
				// We've hit a wall or water.
				done = 1;
				break;
			case '|':
				return;
			default:
				printf ("Error: unexpected content in wallgrid\n");
				exit(0);
		}
	} while (!done);

	// Fill it to the until it overflows
	int spillover = 0;
	do {
		// Go left until a wall or overflowing (space below)
		int left = stream->x;
		while (wallgrid[left-1][stream->y] != '#' && (wallgrid[left][stream->y+1] == '~' || wallgrid[left][stream->y+1] == '#')) {
			
			left--;
		}

		if (wallgrid[left][stream->y+1] == ' ') // --> spilover found
		{
			spillover = 1;
			addstream(left, stream->y);
		}

		// Go right until a wall or overflowing (space below)
		int right = stream->x;
		while (wallgrid[right+1][stream->y] != '#' && (wallgrid[right][stream->y+1] == '~' || wallgrid[right][stream->y+1] == '#')) {
			right++;
		}
		if (wallgrid[right][stream->y+1] == ' ') // --> spilover found 
		{
			spillover = 1;
			addstream(right, stream->y);
		}


		// Mark water level --> ~ when filling, | when overflowing
		char fillchar = spillover ? '|'  : '~';
		for (int x = left ; x <= right; x++) {
			wallgrid[x][stream->y] = fillchar;
		}

		// Next level up to fill the cup!
		stream->y--;
	} while (!spillover);
}

void playstreamlist()
{
	while (streamlist != NULL) {
		struct streamlist* first = streamlist;
		streamlist = first->next;
		playstream(first->stream);
		free(first->stream);
		free(first);
	}
}

void countwater()
{
	int count = 0;
	for (int x = 0 ; x < maxx; x++)
		for (int y = miny; y < maxy; y++)
			count += wallgrid[x][y] == '~' || wallgrid[x][y] == '|';
	printf ("%d cells of water\n", count);
}
void countcontainedwater()
{
	int count = 0;
	for (int x = 0 ; x < maxx; x++)
		for (int y = miny; y < maxy; y++)
			count += wallgrid[x][y] == '~' ;
	printf ("%d cells of contained water\n", count);
}

int main(void)
{
	readwalllist();
	buildwallgrid();
	addstream(500, 0);
	playstreamlist();
	countwater();
	countcontainedwater();
	for (int x = 0; x < maxx; x++)
		free(wallgrid[x]);
	free(wallgrid);
	return 0;

}
