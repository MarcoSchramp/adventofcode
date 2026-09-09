#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define UP	0
#define RIGHT	1
#define DOWN	2
#define LEFT	3

#define MAXSTEP	10000000
#define GROW	10

#define INFECTED	'#'
#define CLEAN		'.'
#define WEAKEND		'W'
#define FLAGGED		'F'

int main(int argc, char* argv[])
{
	char* lines[1000];
	char line[100];
	int linecount = 0;

	while (fgets(line, sizeof line, stdin) != NULL) {
		char *l = strtok(line, "\n ");
		lines[linecount++] = strdup(l);
	}
	int width = strlen(lines[0]);

	// Assuming odd number of cells in each direction, so there is a
	// clearly defined middle
	int x = width / 2;
	int y = linecount / 2;

	int dir = UP;
	int toggleoncount = 0;

	for (int step = 0; step < MAXSTEP; step++) {
		// for (int i = 0; i < linecount; i++) {
		// 	printf("%s\n", lines[i]);
		// }
		// printf("-------\n");

		switch (lines[y][x]) {
			case INFECTED:
				lines[y][x] = FLAGGED;
				dir = (dir + 1) % 4; // turn RIGHT
				break;
			case FLAGGED:
				lines[y][x] = CLEAN;
				dir = (dir + 2) % 4; // reverse
				break;
			case CLEAN:
				lines[y][x] = WEAKEND;
				dir = (dir + 3) % 4; // turn LEFT
				break;
			case WEAKEND:
				lines[y][x] = INFECTED;
				dir = dir; // no direction change
				break;
		}

		if (lines[y][x] == '#') toggleoncount++;

		switch(dir) {
			case UP: y--; break;
			case RIGHT: x++; break;
			case DOWN: y++; break;
			case LEFT: x--; break;
		}


		if (x < 0 || y < 0 || x >= strlen(lines[0]) || y >= linecount) {
			char *newlines[1000];
			int newlinecount = linecount + GROW * 2;
			int newwidth = strlen(lines[0]) + GROW * 2;

			// First create an "empty grid" 20 additional lines, 20 additional positions on a line
			for (int i = 0; i < newlinecount; i++) {
				newlines[i] = malloc(newwidth + 1);
				memset(newlines[i], '.', newwidth);
				newlines[i][newwidth] = 0; // zero-terminate string
			}

			// Blit the old content into the empty grid
			for (int i = 0; i < linecount; i++) {
				memcpy(newlines[i+GROW]+GROW, lines[i], width);
				free(lines[i]);
			}
			for (int i = 0; i < newlinecount; i++)
				lines[i] = newlines[i];
			linecount = newlinecount;
			width = newwidth;	
			x += GROW;
			y += GROW;
		}
		
	}
	printf("(%d, %d), togglecounton count =  %d\n", x, y, toggleoncount);
	return 0;
}
