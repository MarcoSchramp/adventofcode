#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define GRIDSIZE 300

char cells[GRIDSIZE][GRIDSIZE];
int  sum[GRIDSIZE][GRIDSIZE];

int main()
{
	int serialnumber;
	scanf("%d", &serialnumber);

	for (int x = 0; x < GRIDSIZE; x++)
		for (int y = 0; y < GRIDSIZE; y++) {
			int rackid = x + 10;
			cells[x][y] = ((rackid * y + serialnumber) * rackid / 100 ) % 10 - 5;
		}

	memset(sum, 0, sizeof sum);

	int bestx = 0;
	int besty = 0;
	int bestsize;
	int bestpower = -100;
	for (int size = 1; size <= GRIDSIZE; size++) {
		for (int x = 0; x < GRIDSIZE - size; x++)
			for (int y = 0; y < GRIDSIZE - size; y++) {
				for (int dx = 0; dx < size; dx++)
					sum[x][y] += cells[x+dx][y+ size - 1];
				for (int dy = 0; dy < size - 1; dy++)  // Minus one, otherwise the corner cell will be counted twice
					sum[x][y] += cells[x+size -1][y+dy];

				if (sum[x][y] > bestpower) {
					bestpower = sum[x][y];
					bestx = x;
					besty = y;
					bestsize = size;
				}
		}
	}
	printf ("Best position %d,%d,%d\n", bestx, besty, bestsize);
	
	return 0;
}
