
#include <stdio.h>
#include <stdlib.h>

#define GRIDSIZE 300

char cells[GRIDSIZE][GRIDSIZE];

int main()
{
	int serialnumber;
	scanf("%d", &serialnumber);

	for (int x = 0; x < GRIDSIZE; x++)
		for (int y = 0; y < GRIDSIZE; y++) {
			int rackid = x + 10;
			cells[x][y] = ((rackid * y + serialnumber) * rackid / 100 ) % 10 - 5;
		}

	int bestx = 0;
	int besty = 0;
	int bestpower = -100;
	for (int x = 0; x < GRIDSIZE - 3; x++)
		for (int y = 0; y < GRIDSIZE - 3; y++) {
			int grouppower = cells[x][y]   + cells[x+1][y]   + cells[x+2][y]
			               + cells[x][y+1] + cells[x+1][y+1] + cells[x+2][y+1]
			               + cells[x][y+2] + cells[x+1][y+2] + cells[x+2][y+2];
			if (grouppower > bestpower) {
				bestpower = grouppower;
				bestx = x;
				besty = y;
			}
	}
	printf ("Best position %d,%d\n", bestx, besty);
	
	return 0;
}
