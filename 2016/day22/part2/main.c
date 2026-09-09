#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_X 33
#define MAX_Y 30

int mingrid[MAX_X][MAX_Y][MAX_X][MAX_Y];
int movablegrid[MAX_X][MAX_Y];

void init_grids()
{
	memset(movablegrid, 0, sizeof movablegrid);
	for (int x1 = 0; x1 < MAX_X; x1++)
		for (int y1 = 0; y1 < MAX_Y; y1++)
			for (int x2 = 0; x2 < MAX_X; x2++)
				for (int y2 = 0; y2 < MAX_Y; y2++)
					mingrid[x1][y1][x2][y2] = INT_MAX;
}


struct move {
	int moveno;

	// Use char to keep memory footprint low
	char gap_x;
	char gap_y;
	char obj_x;
	char obj_y;
	struct move* prev; // For queue
	struct move* orig; // Dijkstra backtracking
};

struct move * move_fifo_first = NULL;
struct move * move_fifo_last = NULL;

struct move* push(int moveno, char gap_x, char gap_y, char obj_x, char obj_y)
{
	struct move* move = malloc(sizeof *move);
	move->moveno = moveno;
	move->gap_x = gap_x;
	move->gap_y = gap_y;
	move->obj_x = obj_x;
	move->obj_y = obj_y;
	move->prev = NULL;
	if (move_fifo_last)
		move_fifo_last->prev = move;
	move_fifo_last = move;
	if (!move_fifo_first)
		move_fifo_first = move;
	return move;
}

struct move* pop()
{
	struct move* move = move_fifo_first;

	if (move == NULL) return NULL;

	move_fifo_first = move->prev;
	if (!move_fifo_first)
		move_fifo_last = NULL;
	move->prev = NULL;
	return move;
}

void nextmove(struct move* orig, char dir_x, char dir_y) {
	char gap_to_x = orig->gap_x + dir_x;
	char gap_to_y = orig->gap_y + dir_y;

	// Gap cannot move out of bounds
	if (gap_to_x < 0) return;
	if (gap_to_x >= MAX_X) return;
	if (gap_to_y < 0) return;
	if (gap_to_y >= MAX_Y) return;

	// Gap cannot switch with big buckets
	if (!movablegrid[(int) gap_to_x][(int) gap_to_y]) return;

	// move obj of gap wants to switch with obj
	char obj_to_x = orig->obj_x;
	char obj_to_y = orig->obj_y;
	if (gap_to_x == obj_to_x && gap_to_y == obj_to_y) {
		obj_to_x = orig->gap_x;
		obj_to_y = orig->gap_y;
	}

	// We only push if this makes sense
	int prevmoveno = mingrid[(int) gap_to_x]   [(int) gap_to_y]   [(int) obj_to_x]   [(int) obj_to_y ];
	if (prevmoveno > orig->moveno) {
		push(orig->moveno + 1, gap_to_x, gap_to_y, obj_to_x, obj_to_y);
		mingrid[(int) gap_to_x]   [(int) gap_to_y]   [(int) obj_to_x]   [(int) obj_to_y ] = orig->moveno ;
	}
}

 
int main(int argc, char* argv[])
{
	// There is only one "gap" that can move around
	int gap_x = -1;
	int gap_y = -1;
	char line[200];

	init_grids();
	while (fgets(line, sizeof line, stdin)) {
		int size;
		int used;
		int avail;
		int x;
		int y;
		if (sscanf(line, "/dev/grid/node-x%d-y%d %dT %dT %d", &x, &y, &size, &used, &avail) == 5) {
			if (avail > 90) {
				gap_x = x;
				gap_y = y;
			}
			movablegrid[x][y] = used <= 90;
		}
	}

	push(0, gap_x, gap_y, MAX_X - 1, 0);


	// Dijkstra
	while (move_fifo_first) {
		struct move* move = pop();
		// Skip when we can get to this position with fewer steps
		if (move->obj_x == 0 && move->obj_y == 0) {
			printf ("Reached objective in %d steps\n", move->moveno);
			break;
		}
		nextmove(move, 1, 0);
		nextmove(move, 0, 1);
		nextmove(move, -1, 0);
		nextmove(move, 0, -1);
		free(move);
	}


	return 0;
}
