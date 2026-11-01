#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>


struct star {
	int x;
	int y;
	int vx;
	int vy;
	struct star* next;
};

struct star* stardup(struct star* starlist) 
{
	struct star* result = NULL;
	for (; starlist; starlist = starlist->next) {
		struct star* new = malloc (sizeof *new);
		*new = *starlist;
		new->next =result;
		result = new;
	}
	return result;
}

void starfree(struct star* starlist)
{
	while (starlist) {
		struct star* old = starlist;
		starlist = starlist->next;
		free(old);
	}
}

void starstep(struct star* starlist)
{
	for (;starlist; starlist = starlist->next) {
		starlist->x += starlist->vx;
		starlist->y += starlist->vy;
	}
}

long getsize(struct star* starlist)
{
	long minx = LONG_MAX;
	long miny = LONG_MAX;
	long maxx = LONG_MIN;
	long maxy = LONG_MIN;
	for (; starlist; starlist = starlist->next) {
		if (starlist->x < minx) minx = starlist->x;
		if (starlist->y < miny) miny = starlist->y;
		if (starlist->x > maxx) maxx = starlist->x;
		if (starlist->y > maxy) maxy = starlist->y;
	}

	// Calculate surface
	return (maxx - minx)*(maxy-miny);
}
void printstarfield(struct star* starlist)
{
	int minx = INT_MAX;
	int miny = INT_MAX;
	int maxx = INT_MIN;
	int maxy = INT_MIN;
	for (struct star* s = starlist; s; s = s->next) {
		if (s->x < minx) minx = s->x;
		if (s->y < miny) miny = s->y;
		if (s->x > maxx) maxx = s->x;
		if (s->y > maxy) maxy = s->y;
	}
	char* buffer = malloc((maxx - minx + 2)  * sizeof *buffer);

	for (int y = miny ; y <= maxy; y++) {
		// Fill with spaces and terminate with 0
		memset(buffer, ' ', (maxx - minx + 1) );
		buffer[maxx - minx +1] = 0;
		for (struct star* s = starlist; s ; s=s->next)
			if (s->y == y) 
				buffer[s->x - minx] = '*';
		printf ("%s\n", buffer);
	}
	free(buffer);
}

int main()
{
	struct star star;
	struct star* starlist = NULL;

	while (scanf("position=< %d, %d> velocity=<%d,  %d>\n", &star.x, &star.y, &star.vx, &star.vy) == 4) {
		struct star* new = malloc (sizeof *new);
		*new = star;
		new->next =starlist;
		starlist = new;
	}
	
	int minreached = 0;
	long minsurface = LONG_MAX;
	struct star* lists[10] =  {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};
	lists[0] = starlist;
	int generation = 0;
	int mingeneration = 0;
	while (minreached < 1) {
		generation++;
		if (lists[9] != NULL)
			starfree(lists[9]);
		for (int i = 8; i >= 0; i--)
			lists[i+1] = lists[i];
		lists[0] = stardup(lists[0]);
		starstep(lists[0]);
		long surface = getsize(lists[0]);
		if (surface < minsurface) {
			minsurface = surface;
			mingeneration = generation;
		}
		else {
			minreached++;
		}
	}

	// Print 1, because list[0] contains a starfield with larger surface
	printstarfield(lists[1]);	

	printf ("Reached after %d seconds\n", mingeneration);
	

	return 0;
}
