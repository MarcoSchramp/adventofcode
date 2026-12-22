#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXROWS 200
#define MAXCOLS 200
#define MAXCELLS (MAXROWS * MAXCOLS)

enum { UNKNOWN, ON, OFF };                    // State of a border between two cells
enum { NORTH, EAST, SOUTH, WEST, DIRS };

// The six shapes, the directions they connect to (bit d = direction d), and their cost
#define BIT(d) (1 << (d))
const struct { char code; int connects; unsigned long cost; } shapes[] = {
	{ 'F', BIT(EAST)  | BIT(SOUTH),  5 },
	{ '7', BIT(WEST)  | BIT(SOUTH),  7 },
	{ 'L', BIT(EAST)  | BIT(NORTH), 11 },
	{ 'J', BIT(WEST)  | BIT(NORTH), 13 },
	{ '-', BIT(EAST)  | BIT(WEST),   3 },
	{ '|', BIT(NORTH) | BIT(SOUTH),  2 },
};
#define SHAPES (sizeof shapes / sizeof *shapes)

char map[MAXROWS][MAXCOLS + 3];               // Room for \r, \n and the terminating zero
int rows, cols, cells;
int tracecells;                               // Number of cells that are not '#'

// Cells are numbered 0 .. cells-1, row by row.
// Each border is stored once: with the cell to its left, or the cell above it.
int eastborder[MAXCELLS];
int southborder[MAXCELLS];

// Only valid for the two end cells of a chain. A loose cell is a chain of length 1.
int otherend[MAXCELLS];
int chainlength[MAXCELLS];

int loopruleactive = 0;                       // Part 1 uses rule 1 only, part 2 uses both rules

void error(const char *message)
{
	fprintf(stderr, "%s\n", message);
	exit(EXIT_FAILURE);
}

// ---------- Undo log: every change is recorded, so a wrong guess can be taken back ----------

struct change { int *address; int oldvalue; } *undolog;
size_t undo_count = 0, undo_size = 0;

void change(int *address, int value)
{
	if (undo_count == undo_size) {
		undo_size = undo_size ? 2 * undo_size : 1024;
		undolog = realloc(undolog, undo_size * sizeof *undolog);
		if (!undolog) error("Out of memory");
	}
	undolog[undo_count++] = (struct change) { address, *address };
	*address = value;
}

void undo(size_t mark)
{
	while (undo_count > mark) {
		undo_count--;
		*undolog[undo_count].address = undolog[undo_count].oldvalue;
	}
}

// ---------- Queue of cells that must be checked again (each cell at most once) ----------

int queue[MAXCELLS], queue_first = 0, queue_count = 0;
char inqueue[MAXCELLS];

void enqueue(int cell)
{
	if (inqueue[cell]) return;
	inqueue[cell] = 1;
	queue[(queue_first + queue_count++) % MAXCELLS] = cell;
}

int dequeue(void)
{
	int cell = queue[queue_first];
	queue_first = (queue_first + 1) % MAXCELLS;
	queue_count--;
	inqueue[cell] = 0;
	return cell;
}

// ---------- Borders ----------

// Returns the border of a cell and its neighbour on the other side, or NULL at the map edge
int *getborder(int cell, int dir, int *neighbour)
{
	int row = cell / cols, col = cell % cols;
	switch (dir) {
		case NORTH: if (row == 0)        return NULL; *neighbour = cell - cols; return &southborder[*neighbour];
		case EAST:  if (col == cols - 1) return NULL; *neighbour = cell + 1;    return &eastborder[cell];
		case SOUTH: if (row == rows - 1) return NULL; *neighbour = cell + cols; return &southborder[cell];
		default:    if (col == 0)        return NULL; *neighbour = cell - 1;    return &eastborder[*neighbour];
	}
}

// Sets a border to ON or OFF. Returns 0 when that is a contradiction.
int setborder(int cell, int dir, int value)
{
	int neighbour;
	int *border = getborder(cell, dir, &neighbour);

	if (!border) return value == OFF;               // Nothing can cross the map edge
	if (*border != UNKNOWN) return *border == value;

	if (value == ON) {
		if (otherend[cell] == neighbour) {
			// This closes a loop, which is only allowed when it contains all cells
			if (chainlength[cell] != tracecells) return 0;
		}
		else {
			// Join two chains: only the two far ends need to be updated
			int end1 = otherend[cell], end2 = otherend[neighbour];
			int length = chainlength[cell] + chainlength[neighbour];
			change(&otherend[end1], end2);
			change(&otherend[end2], end1);
			change(&chainlength[end1], length);
			change(&chainlength[end2], length);
			enqueue(end1);
			enqueue(end2);
		}
	}
	change(border, value);
	enqueue(cell);
	enqueue(neighbour);
	return 1;
}

// ---------- The two rules ----------

int applyrules(int cell)
{
	int neighbour, *border;
	int on = 0, unknown = 0;

	for (int dir = 0; dir < DIRS; dir++)
		if ((border = getborder(cell, dir, &neighbour))) {
			on      += *border == ON;
			unknown += *border == UNKNOWN;
		}

	// Rule 1: a trace connects in exactly two directions
	if (on > 2 || on + unknown < 2) return 0;
	int value = on == 2 ? OFF : on + unknown == 2 ? ON : UNKNOWN;

	for (int dir = 0; dir < DIRS; dir++) {
		border = getborder(cell, dir, &neighbour);
		if (!border || *border != UNKNOWN) continue;

		if (value != UNKNOWN) {
			if (!setborder(cell, dir, value)) return 0;
		}
		// Rule 2: don't join both ends of the same chain, unless that completes the loop
		else if (loopruleactive && otherend[cell] == neighbour && chainlength[cell] != tracecells) {
			if (!setborder(cell, dir, OFF)) return 0;
		}
	}
	return 1;
}

// Applies the rules until nothing changes. Returns 0 on a contradiction.
int propagate(void)
{
	int ok = 1;
	while (queue_count > 0) {
		int cell = dequeue();                   // On a contradiction, just empty the queue
		if (ok && map[cell / cols][cell % cols] != '#') ok = applyrules(cell);
	}
	return ok;
}

// Sets a border and follows all consequences. Returns 0 on a contradiction.
int trybordervalue(int cell, int dir, int value)
{
	int ok = setborder(cell, dir, value);
	return propagate() && ok;
}

// ---------- Search: only needed when the rules get stuck ----------

int solve(void)
{
	int guesscell, guessdir;
	int progress;

	// Try both values of each unknown border. If one fails, the other must be right.
	do {
		int longest = 0;
		progress = 0;
		guesscell = -1;
		guessdir = EAST;

		for (int cell = 0; cell < cells; cell++)
			for (int dir = EAST; dir <= SOUTH; dir++) {
				int neighbour;
				int *border = getborder(cell, dir, &neighbour);
				if (!border || *border != UNKNOWN) continue;

				size_t mark = undo_count;
				int canbeon = trybordervalue(cell, dir, ON);
				undo(mark);
				int canbeoff = trybordervalue(cell, dir, OFF);
				undo(mark);

				if (!canbeon && !canbeoff) return 0;
				if (!canbeon || !canbeoff) {
					trybordervalue(cell, dir, canbeon ? ON : OFF);
					progress = 1;
				}
				else if (chainlength[cell] + chainlength[neighbour] > longest) {
					// Both are possible: remember the border between the longest chains
					longest = chainlength[cell] + chainlength[neighbour];
					guesscell = cell;
					guessdir = dir;
				}
			}
	} while (progress);

	if (guesscell == -1) return 1;                  // No unknown borders left: solved

	// Guess, and backtrack when it turns out to be wrong
	size_t mark = undo_count;
	if (trybordervalue(guesscell, guessdir, ON) && solve()) return 1;
	undo(mark);
	return trybordervalue(guesscell, guessdir, OFF) && solve();
}

// ---------- Input and output ----------

void readmap(void)
{
	char line[MAXCOLS + 3];
	while (fgets(line, sizeof line, stdin)) {
		line[strcspn(line, "\r\n")] = 0;
		int length = strlen(line);
		if (length == 0) continue;
		if (rows == MAXROWS || length > MAXCOLS) error("Map too large");
		if (line[strspn(line, "F7LJ-|.#")]) error("Unexpected character in map");
		if (rows > 0 && length != cols) error("Map not rectangular");
		cols = length;
		strcpy(map[rows++], line);
	}
	if (rows == 0) error("Empty map");
	cells = rows * cols;
}

// Translates the known cells of the map to borders. Returns 0 on a contradiction.
int initborders(void)
{
	for (int cell = 0; cell < cells; cell++) {
		otherend[cell] = cell;
		chainlength[cell] = 1;
		tracecells += map[cell / cols][cell % cols] != '#';
	}
	for (int cell = 0; cell < cells; cell++) {
		char code = map[cell / cols][cell % cols];
		enqueue(cell);
		if (code == '.') continue;

		int connects = 0;                       // Stays 0 for '#': all borders OFF
		for (size_t i = 0; i < SHAPES; i++)
			if (shapes[i].code == code) connects = shapes[i].connects;
		for (int dir = 0; dir < DIRS; dir++)
			if (!setborder(cell, dir, connects & BIT(dir) ? ON : OFF)) return 0;
	}
	return 1;
}

// Writes all cells with a known shape to the map and returns the total cost
unsigned long updatemap(void)
{
	unsigned long total = 0;
	for (int cell = 0; cell < cells; cell++) {
		int row = cell / cols, col = cell % cols;
		int connects = 0, neighbour, *border;
		for (int dir = 0; dir < DIRS; dir++)
			if ((border = getborder(cell, dir, &neighbour)) && *border == ON) connects |= BIT(dir);
		for (size_t i = 0; i < SHAPES; i++)
			if (shapes[i].connects == connects) {
				map[row][col] = shapes[i].code;
				total += shapes[i].cost * (1 + row + 1000 * col);
			}
	}
	return total;
}

int main(void)
{
	readmap();

	// Part 1: rule 1 only
	if (!initborders() || !propagate()) error("No solution found");
	printf("Total cost = %lu\n", updatemap());

	// Part 2: add rule 2, check all cells again, and search if needed
	loopruleactive = 1;
	for (int cell = 0; cell < cells; cell++) enqueue(cell);
	if (!propagate() || !solve()) error("No solution found");
	printf("Total cost complete = %lu\n", updatemap());

	for (int row = 0; row < rows; row++) puts(map[row]);
	free(undolog);
	return 0;
}

