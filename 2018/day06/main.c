#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAXDIST 10000

struct point {
	int x;
	int y;
	int isinfinite;
	int cellcount;
	struct point* next;
};

struct cell {
	int distance;
	int sumdistance;
	struct point* point;
};


int main()
{
	struct point* list =  NULL;
	char line[100];

	// Read the file
	while(fgets(line, sizeof line, stdin) != NULL) {
		char* x_string = strtok(line, ", \n");
		char* y_string = strtok(NULL, ", \n");
		struct point* new = malloc(sizeof *new);
		new->x = atoi(x_string);
		new->y = atoi(y_string);
		new->isinfinite = 0; // Assume not infininte, may change later
		new->cellcount = 0; // Count set later
		new->next = list;
		list = new;
	}
	
	// Determine search area
	struct point min;
	struct point max;
	min.x = INT_MAX;
	min.y = INT_MAX;
	max.x = INT_MIN;
	max.y = INT_MIN;
	for (struct point *s = list; s; s=s->next) {
		min.x = s->x < min.x ? s->x : min.x;
		min.y = s->y < min.y ? s->y : min.y;
		max.x = s->x > max.x ? s->x : max.x;
		max.y = s->y > max.y ? s->y : max.y;
	}

	min.x--;
	min.y--;
	max.x += 2;
	max.y += 2;

	// Initialize grid
	int no_of_columns = max.x - min.x;
	int no_of_rows = max.y - min.y;
	struct cell** cells = malloc (sizeof *cells * no_of_columns);
	for (int x = 0 ; x < no_of_columns; x++) {
		cells[x] = malloc (sizeof **cells * no_of_rows);
		for (int y = 0; y < no_of_rows; y++) {
			cells[x][y].distance = INT_MAX;
			cells[x][y].point =  NULL;
			cells[x][y].sumdistance =  0;
		}
	}

	for (struct point* p = list; p; p = p->next) {
		for (int x = 0 ; x < no_of_columns; x++) {
			for (int y = 0; y < no_of_rows; y++) {
				int distance_x = x + min.x - p->x;
				int distance_y = y + min.y - p->y;
				distance_x = distance_x < 0 ? -distance_x : distance_x;
				distance_y = distance_y < 0 ? -distance_y : distance_y;
				int distance = distance_x + distance_y;

				struct cell* cell = &cells[x][y];
				if (distance < cell->distance) {
					cell->distance = distance;
					cell->point = p;
				}
				else if (distance == cell->distance) {
					cell->point = NULL;
				}
				cell->sumdistance += distance;
			}
		}
	}


	for (int x = 0 ; x < no_of_columns; x++) {
		if (cells[x][0].point)            cells[x][0].point->isinfinite = 1;
		if (cells[x][no_of_rows-1].point) cells[x][no_of_rows-1].point->isinfinite = 1;
	}
	for (int y = 0; y < no_of_rows; y++) {
		if (cells[0][y].point)               cells[0][y].point->isinfinite = 1;
		if (cells[no_of_columns-1][y].point) cells[no_of_columns-1][y].point->isinfinite = 1;
	}

	int rangecount = 0;
	for (int x = 0 ; x < no_of_columns; x++) 
		for (int y = 0; y < no_of_rows; y++)  {
			if (cells[x][y].sumdistance < MAXDIST)
				rangecount++;
	
			if (cells[x][y].point)
				cells[x][y].point->cellcount++;
		}

	
	struct point *largest = NULL; 
	for (struct point* p = list; p; p = p->next) 
		if ((largest == NULL || p->cellcount > largest->cellcount) && !p->isinfinite)
			largest = p;
	printf ("Part 1: Largest size = %d\n", largest->cellcount);

	printf ("Part 2: %d cells within %d distance\n", rangecount, MAXDIST);

	return 0;
}
