#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define MAP_MAXROWS 200
#define CHAIN_MAX 400
#define PATHLENGTH_MAX	100


#define EFF	'F'
#define SEVEN	'7'
#define ELL	'L'
#define JEY	'J'
#define DOT	'.'
#define HASH	'#'
#define HOR	'-'
#define VERT	'|'
char validchars[] = { EFF, SEVEN, ELL, JEY, DOT, HASH, HOR, VERT , 0 };

char** map;
size_t map_maxrows = 0;
size_t map_maxcols = 0;

// A position
struct pos {
	size_t row;
	size_t col;
};
struct direction {
	int drow;
	int dcol;
};

// This structure is used during evaluation for possible paths to follow
// in open space
struct state {
	struct pos pos;
	char pipecode;
	struct direction direction;
	struct direction origdirection;
	char* nextpipecode;
};

// Forward declaration
struct chainlist;

// List of paths that can be followed from end[0].pos to end[1].pos (and their corresponding chainlist)
struct foundchainlist {
	// Begin and endpoint of path
	struct pos end; 

	// Indicates if it's the start or endpoint. this is relevant for pipes that are one character 
	// long, because there the position is the same
	int endindex;

	// For faster traversing this list
	struct chainlist* chainlist;
	// All points in the path with the pipe-code needed for that path

	struct {
		struct pos pos;
		char pipecode;
	} points[PATHLENGTH_MAX];
	// Number of points in the path
	size_t points_count;

	// Next path
	struct foundchainlist* next;
};

struct chainlist {
	struct {
		struct pos pos; //position where pipe starts/ends
		struct direction direction; // Outbound direction!
		struct foundchainlist* foundchainlist; // List of possible paths to next pipes
	} ends[2];
	struct chainlist* next;
};

struct chainlist* chainlist = NULL;


const struct direction DIR_NORTH = { -1,  0 };
const struct direction DIR_EAST  = {  0,  1 };
const struct direction DIR_SOUTH = {  1,  0 };
const struct direction DIR_WEST  = {  0, -1 };

// Functions or macros / performance!!!
struct pos adddir(struct pos pos, struct direction dir) { return (struct pos) { pos.row + dir.drow, pos.col + dir.dcol }; }
char mappos(struct pos pos) { return map[pos.row][pos.col] ; }
void setmappos(struct pos pos, char c) { map[pos.row][pos.col] = c; }
int samedirection(struct direction dir1, struct direction dir2) { return dir1.drow == dir2.drow && dir1.dcol == dir2.dcol; }
int samepos(struct pos pos1, struct pos pos2) { return pos1.row == pos2.row && pos1.col == pos2.col; }
struct direction negdir(struct direction dir) { return (struct direction) { -dir.drow, -dir.dcol}; }

void error(char *s,...)
{
	va_list va;
	va_start(va, s);
	vfprintf (stderr, s, va);
	va_end(va);
	exit(EXIT_FAILURE);
}

void readmap()
{
	// Reading rectangular map

	// First allocate memory
	if (!(map = malloc(MAP_MAXROWS * sizeof *map))) { error ("Out of memory\n"); }

	char *line = NULL;
	size_t line_size = 0;
	while (getline(&line, &line_size, stdin) != -1) {
		// Remove CR and NL
		for (char *c = line; *c; c++)
			if (*c == '\n' || *c == '\r') *c = 0;
		if (line[strspn(line, validchars)] != 0) error ("Unexpected input on line %zu\n", map_maxrows+1);
		if (map_maxrows == 0) map_maxcols = strlen(line);
		if (map_maxrows != 0 && map_maxcols != strlen(line)) error ("Map not rectangular on line %zu\n", map_maxrows +1);


		// No need to allocate for terminating zero.

		// Assigning memory of linebuffer map
		if (map_maxrows == MAP_MAXROWS) error ("Input map has to many rows");
		map[map_maxrows++] = line;
		// Next getline() must allocate new read-buffer
		line =  NULL;
		line_size = 0;
		
	}

	// getline may allocate buffer, even when it didn't read anything
	if (line) free(line);
}

size_t countdotsinmap()
{
	size_t counter = 0;
	for (size_t row = 0; row < map_maxrows; row++)
		for (size_t col = 0; col < map_maxcols; col++)
			counter += mappos((struct pos) {row, col}) == DOT;
	return counter;
}

#define BLOCK 0
#define PIPE 1
#define OPEN 2
#define OPTIONS_MAX 3

struct eval { /*int north, east, south, west; */ char out; char* options; } evals [OPTIONS_MAX * OPTIONS_MAX * OPTIONS_MAX * OPTIONS_MAX /* 81 */] = {
//		N	E	S	W	out , 	options (favour anti-clockwise move)
	{ /*	BLOCK,	BLOCK,	BLOCK,	BLOCK, */	DOT ,	"" }, // Unreachable
	{ /*	PIPE,	BLOCK,	BLOCK,	BLOCK, */	DOT ,	"" }, // Not sure r .
	{ /*	OPEN,	BLOCK,	BLOCK,	BLOCK, */	DOT ,	"" },

	{ /*	BLOCK,	PIPE,	BLOCK,	BLOCK, */	DOT ,	"" }, // . (it's a dead end, does not connect with 2 others 
	{ /*	PIPE,	PIPE,	BLOCK,	BLOCK, */	ELL ,	"L" },
	{ /*	OPEN,	PIPE,	BLOCK,	BLOCK, */	ELL ,	"L" },

	{ /*	BLOCK,	OPEN,	BLOCK,	BLOCK, */	DOT ,	"" }, // It's a dead end
	{ /*	PIPE,	OPEN,	BLOCK,	BLOCK, */	ELL ,	"L" },
	{ /*	OPEN,	OPEN,	BLOCK,	BLOCK, */	ELL ,	"L" },

	{ /*	BLOCK,	BLOCK,	PIPE,	BLOCK, */	DOT ,	"" }, // It's a dead end)
	{ /*	PIPE,	BLOCK,	PIPE,	BLOCK, */	VERT ,	"|" },
	{ /*	OPEN,	BLOCK,	PIPE,	BLOCK, */	VERT ,	"|" }, // Creates a hole during expansion, but is valid during matching

	{ /*	BLOCK,	PIPE,	PIPE,	BLOCK, */	EFF ,	"F" },
	{ /*	PIPE,	PIPE,	PIPE,	BLOCK, */	DOT ,	"" }, // No T allowed
	{ /*	OPEN,	PIPE,	PIPE,	BLOCK, */	EFF ,	"F" },

	{ /*	BLOCK,	OPEN,	PIPE,	BLOCK, */	EFF ,	"F" },
	{ /*	PIPE,	OPEN,	PIPE,	BLOCK, */	VERT ,	"|" },
	{ /*	OPEN,	OPEN,	PIPE,	BLOCK, */	DOT ,	"|F" },

	{ /*	BLOCK,	BLOCK,	OPEN,	BLOCK, */	DOT ,	"" }, // It's a dead end
	{ /*	PIPE,	BLOCK,	OPEN,	BLOCK, */	VERT ,	"|" }, // Creates a hole during expansion, but is valid during matching
	{ /*	OPEN,	BLOCK,	OPEN,	BLOCK, */	VERT ,	"|" }, // Initiating a pipe, because there must be a pipe

	{ /*	BLOCK,	PIPE,	OPEN,	BLOCK, */	EFF ,	"F" },
	{ /*	PIPE,	PIPE,	OPEN,	BLOCK, */	ELL ,	"L" },
	{ /*	OPEN,	PIPE,	OPEN,	BLOCK, */	DOT ,	"LF" },

	{ /*	BLOCK,	OPEN,	OPEN,	BLOCK, */	EFF ,	"F" }, 
	{ /*	PIPE,	OPEN,	OPEN,	BLOCK, */	DOT ,	"L|" },
	{ /*	OPEN,	OPEN,	OPEN,	BLOCK, */	DOT ,	"|LF" } ,

	{ /*	BLOCK,	BLOCK,	BLOCK,	PIPE, */	DOT ,	"" }, // It's a dead end
	{ /*	PIPE,	BLOCK,	BLOCK,	PIPE, */	JEY ,	"J" },
	{ /*	OPEN,	BLOCK,	BLOCK,	PIPE, */	JEY ,	"J" },

	{ /*	BLOCK,	PIPE,	BLOCK,	PIPE, */	HOR ,	"-" },
	{ /*	PIPE,	PIPE,	BLOCK,	PIPE, */	DOT ,	"" }, // T not allowed
	{ /*	OPEN,	PIPE,	BLOCK,	PIPE, */	HOR ,	"-" },

	{ /*	BLOCK,	OPEN,	BLOCK,	PIPE, */	HOR ,	"-" }, // Createsa how during expansion, but is valid during matching
	{ /*	PIPE,	OPEN,	BLOCK,	PIPE, */	JEY ,	"J" },
	{ /*	OPEN,	OPEN,	BLOCK,	PIPE, */	DOT ,	"J-" },

	{ /*	BLOCK,	BLOCK,	PIPE,	PIPE, */	SEVEN ,	"7" },
	{ /*	PIPE,	BLOCK,	PIPE,	PIPE, */	DOT ,	"" }, // T not allowed
	{ /*	OPEN,	BLOCK,	PIPE,	PIPE, */	SEVEN ,	"7" },

	{ /*	BLOCK,	PIPE,	PIPE,	PIPE, */	DOT ,	"" }, // T not allowed
	{ /*	PIPE,	PIPE,	PIPE,	PIPE, */	DOT ,	"" }, // X not allowed
	{ /*	OPEN,	PIPE,	PIPE,	PIPE, */	DOT ,	"" }, // T not allowed

	{ /*	BLOCK,	OPEN,	PIPE,	PIPE, */	SEVEN ,	"7" }, 
	{ /*	PIPE,	OPEN,	PIPE,	PIPE, */	DOT ,	"" }, // T not allowed
	{ /*	OPEN,	OPEN,	PIPE,	PIPE, */	SEVEN ,	"7" },

	{ /*	BLOCK,	BLOCK,	OPEN,	PIPE, */	SEVEN ,	"7" },
	{ /*	PIPE,	BLOCK,	OPEN,	PIPE, */	JEY ,	"J" },
	{ /*	OPEN,	BLOCK,	OPEN,	PIPE, */	DOT ,	"J7" },

	{ /*	BLOCK,	PIPE,	OPEN,	PIPE, */	HOR ,	"-" },
	{ /*	PIPE,	PIPE,	OPEN,	PIPE, */	DOT ,	"" }, // T not allowed
	{ /*	OPEN,	PIPE,	OPEN,	PIPE, */	HOR ,	"-" },

	{ /*	BLOCK,	OPEN,	OPEN,	PIPE, */	DOT ,	"-7" },
	{ /*	PIPE,	OPEN,	OPEN,	PIPE, */	JEY ,	"J" },
	{ /*	OPEN,	OPEN,	OPEN,	PIPE, */	DOT ,	"J-7" },

	{ /*	BLOCK,	BLOCK,	BLOCK,	OPEN, */	DOT ,	"" }, // Dead end
	{ /*	PIPE,	BLOCK,	BLOCK,	OPEN, */	JEY ,	"J" }, // 
	{ /*	OPEN,	BLOCK,	BLOCK,	OPEN, */	JEY ,	"J" },

	{ /*	BLOCK,	PIPE,	BLOCK,	OPEN, */	HOR ,	"-"}, // valid during matching, but not valid during expansion
	{ /*	PIPE,	PIPE,	BLOCK,	OPEN, */	ELL ,	"L"},
	{ /*	OPEN,	PIPE,	BLOCK,	OPEN, */	DOT ,	"-L" },

	{ /*	BLOCK,	OPEN,	BLOCK,	OPEN, */	HOR ,	"-" },
	{ /*	PIPE,	OPEN,	BLOCK,	OPEN, */	DOT ,	"JL" },
	{ /*	OPEN,	OPEN,	BLOCK,	OPEN, */	DOT ,	"LJ-" },  // Not reached

	{ /*	BLOCK,	BLOCK,	PIPE,	OPEN, */	SEVEN ,	"7" },
	{ /*	PIPE,	BLOCK,	PIPE,	OPEN, */	VERT ,	"|" },
	{ /*	OPEN,	BLOCK,	PIPE,	OPEN, */	DOT ,	"7|" },

	{ /*	BLOCK,	PIPE,	PIPE,	OPEN, */	EFF ,	"F" },
	{ /*	PIPE,	PIPE,	PIPE,	OPEN, */	DOT ,	"" }, // T not allowed
	{ /*	OPEN,	PIPE,	PIPE,	OPEN, */	EFF ,	"F" },

	{ /*	BLOCK,	OPEN,	PIPE,	OPEN, */	DOT ,	"7F" },
	{ /*	PIPE,	OPEN,	PIPE,	OPEN, */	VERT ,	"|" },
	{ /*	OPEN,	OPEN,	PIPE,	OPEN, */	DOT ,	"7|F" },

	{ /*	BLOCK,	BLOCK,	OPEN,	OPEN, */	SEVEN ,	"7" },
	{ /*	PIPE,	BLOCK,	OPEN,	OPEN, */	DOT ,	"|J" },
	{ /*	OPEN,	BLOCK,	OPEN,	OPEN, */	DOT ,	"|J7" },  // Not reached

	{ /*	BLOCK,	PIPE,	OPEN,	OPEN, */	DOT ,	"F-" },
	{ /*	PIPE,	PIPE,	OPEN,	OPEN, */	ELL ,	"L"},
	{ /*	OPEN,	PIPE,	OPEN,	OPEN, */	DOT ,	"F-L" },

	{ /*	BLOCK,	OPEN,	OPEN,	OPEN, */	DOT ,	"-F7"},  // Not reached
	{ /*	PIPE,	OPEN,	OPEN,	OPEN, */	DOT ,	"L|J" },
	{ /*	OPEN,	OPEN,	OPEN,	OPEN, */	DOT ,	"FJ7L-|"}  // Not reached
};


#define NORTH	0
#define EAST	1
#define SOUTH	2
#define WEST	3
#define MAX_DIR	4


#define POS_F		0  /* F represents a pipe from east to south or vv */
#define POS_7		1  /* 7 represents a pipe from west to south or vv */
#define POS_L		2  /* L represents a pipe from east to north or vv */
#define POS_J		3  /* J represents a pipe from west to north or vv */
#define POS_DOT		4  /* . represents an empty cell */
#define POS_HASH	5  /* # represents a blocked cell */
#define POS_MIN		6  /* - represents a pipe running east to west or vv */
#define POS_PIPE	7  /* | represents a pipe running north to south or vv */
#define POS_MAX		8  /* Maximum of the enum, used for array sizing */

int blockpipeopenmap[MAX_DIR][POS_MAX] = {
	/*	 	POS_F	POS_7	POS_L	POS_J	POS_DOT	POS_HASH	POS_MIN	POS_PIPE */
/* NORTH */	{	PIPE,	PIPE,	BLOCK,	BLOCK,	OPEN,	BLOCK,		BLOCK,	PIPE },
/* EAST */	{	BLOCK,	PIPE,	BLOCK,	PIPE,	OPEN,	BLOCK,		PIPE,	BLOCK },
/* SOUTH */	{	BLOCK,	BLOCK,	PIPE,	PIPE,	OPEN,	BLOCK,		BLOCK,	PIPE },
/* WEST */	{	PIPE,	BLOCK,	PIPE,	BLOCK,	OPEN,	BLOCK,		PIPE,	BLOCK }
};

// Simple translation unit: translates character into index for arrays and maps
int getindex(char c)
{
	switch(c) {
		case EFF: return POS_F;
		case SEVEN: return POS_7;
		case ELL: return POS_L;
		case JEY: return POS_J;
		case DOT: return POS_DOT;
		case HASH: return POS_HASH;
		case HOR: return POS_MIN;
		case VERT: return POS_PIPE;
		default: error ("Cannot map character %c\n", c); return -1;
	}
}


// Logic to return the correct entry from the fill table. Special logic for border,
// because border will not allow entry/exit of pipe
struct eval* evalpos(struct pos pos)
{
	int north, east, south, west;
	if (pos.row == 0)               north = BLOCK; else north = blockpipeopenmap[NORTH][ getindex( mappos( adddir(pos, DIR_NORTH) ))];
	if (pos.col == map_maxcols - 1) east  = BLOCK; else east  = blockpipeopenmap[EAST ][ getindex( mappos( adddir(pos, DIR_EAST ) ))];
	if (pos.row == map_maxrows - 1) south = BLOCK; else south = blockpipeopenmap[SOUTH][ getindex( mappos( adddir(pos, DIR_SOUTH) ))];
	if (pos.col == 0)               west  = BLOCK; else west  = blockpipeopenmap[WEST ][ getindex( mappos( adddir(pos, DIR_WEST ) ))];

	int index = north + OPTIONS_MAX*east + OPTIONS_MAX*OPTIONS_MAX*south + OPTIONS_MAX*OPTIONS_MAX*OPTIONS_MAX*west;
	return &evals[index];
}

// Cost table for calculating cost: each type of pipe has different cost
unsigned long costtable [] = {
/*      POS_F, POS_7, POS_L, POS_J, POS_DOT, POS_HASH, POS_MIN, POS_PIPE */
	5,     7,     11,    13,    0,       0,        3,       2 
	
};

// This is used by the path-finding routine.
// Path finding uses a stack for back-tracking.
// Basic stack implementation based on array --> Has low
// limit of number of items on stack
struct state statestack[PATHLENGTH_MAX];
size_t statestack_top = 0;

void push(struct state state)
{
	if (statestack_top == PATHLENGTH_MAX) error ("Out of stack space, possible path loo long");
	statestack[statestack_top++] = state;
}

struct state pop()
{
	if (statestack_top == 0) error ("Stack underflow\n");
	return statestack[--statestack_top];
}


// Step function to find the next direction when following a pipe
// given the inbound direction
struct direction followpipe(struct pos current, struct direction dir)
{
	switch (mappos(current)) {
		case EFF: if (samedirection(dir, DIR_NORTH)) return DIR_EAST ; else return DIR_SOUTH;
 		case SEVEN: if (samedirection(dir, DIR_NORTH)) return DIR_WEST ; else return DIR_SOUTH;
 		case ELL: if (samedirection(dir, DIR_SOUTH)) return DIR_EAST ; else return DIR_NORTH;
 		case JEY: if (samedirection(dir, DIR_SOUTH)) return DIR_WEST ; else return DIR_NORTH;
 		case DOT: return dir;
 		case HASH: error ("Cannot find direction on #\n"); break;
 		case HOR: return dir;
 		case VERT: return dir;
		default: error ("Unexpected code on position %zu, %zu\n", current.row, current.col); 
	}
	// Just to keep the compiler silent. error() does not return..
	return (struct direction) { 0, 0 };
}

// Simply follows the direction
struct state findnext(struct state state)
{
	state.pos = adddir(state.pos, state.direction);
	state.pipecode = mappos(state.pos);
	return state;
}


size_t countchainlist()
{
	size_t count = 0;
	for (struct chainlist* cl = chainlist; cl; cl = cl->next) count++;
	return count;
}

struct chainlist* findinchainlist(struct pos pos)
{
	for (struct chainlist* cl = chainlist; cl; cl = cl->next)
		for (size_t i = 0; i < sizeof chainlist->ends / sizeof *chainlist->ends; i++) 
			if (cl->ends[i].pos.row == pos.row && cl->ends[i].pos.col == pos.col) return cl;
	return NULL;
}



// Routine that finds paths form startpos, going into direction indicated
// The path includes the points of the known paths that it connects to
// This eases the connection routine later
// The input pos is the entry or exit of the pipe (not an open field)
struct foundchainlist* findpath(struct pos startpos, struct direction direction)
{
	struct foundchainlist* result = NULL;

	// Step to the exit point of the pipe
	char pipecode = mappos(startpos);
	struct state state = { startpos, pipecode, direction , direction, NULL };


	// step to the open field (a step without any options)
	push(state);
	state = findnext(state);
	state.direction = followpipe(state.pos, state.direction);
	state.nextpipecode = NULL;

	do {

		// When arriving at a DOT or when the current state is exploring a list of possible next
		// pipe codes
		if (state.pipecode == DOT || state.nextpipecode) {
			if (state.nextpipecode == NULL) {
				// We have have not explored from this position before
				// so let's explore with the first option
				struct eval* eval = evalpos(state.pos);
				state.nextpipecode = eval->options;
				state.origdirection = state.direction;
			}
			if (*state.nextpipecode == '\0') {
				// We've reached all options and gotten nowhere, popback
				// Restore map with original value (possibly a DOT)
				setmappos(state.pos, state.pipecode);

				// backtrack
				state = pop();
			}
			else {
				// Replace DOT with a code from the possibilities
				setmappos(state.pos, *state.nextpipecode);
				state.nextpipecode++;

				// Recalculate direction, based on selected pipecode
				state.direction = followpipe(state.pos, state.origdirection);
				
				push(state);
				state = findnext(state);
				// new direction is set when arriving on position
				state.direction = followpipe(state.pos, state.direction);
				state.nextpipecode = NULL;
			}
		}
		else {

			// Due to the structure of the eval table, this must always be a
			// pipe code, where the pipe nicely fits with the pipe generated from
			// eval.
			// So, we've found an entrypoint to a pipe--> register path as alternative solution

			struct chainlist* startchainlist = findinchainlist(startpos);
			struct chainlist* endchainlist = findinchainlist(state.pos);

			// Option cannot connect to start and end of the same chainlist --> Ignore this option
			// CLAUDE: Exception: the last remaining chain must connect to itself to close the loop
			//if (startchainlist != endchainlist) {
			if (startchainlist != endchainlist || chainlist->next == NULL) {
				struct foundchainlist* newfoundchainlist = malloc (sizeof *newfoundchainlist);
				if (!newfoundchainlist) error ("Out of memory\n");

				newfoundchainlist->end = state.pos;

				// CLAUDE ADDITION FOR DEALING WITH CHAINS OF ONE CELL
				// A chain of one cell has both ends on the same position, so compare the direction too
				struct direction inbound = statestack[statestack_top - 1].direction;
				newfoundchainlist->endindex =
					samepos(endchainlist->ends[0].pos, state.pos) &&
					samedirection(endchainlist->ends[0].direction, negdir(inbound)) ? 0 : 1;

				// Find the associated chains...
				newfoundchainlist->chainlist = endchainlist;

				if (statestack_top >= PATHLENGTH_MAX - 1) error ("Path too long\n");

				// Remember which fields where used to find this chain.
				newfoundchainlist->points_count = statestack_top + 1;
				for (size_t i = 0; i < statestack_top; i++) {
					newfoundchainlist->points[i].pos = statestack[i].pos;
					newfoundchainlist->points[i].pipecode = mappos(statestack[i].pos);
				}
				// Add last
				newfoundchainlist->points[statestack_top].pos = state.pos;
				newfoundchainlist->points[statestack_top].pipecode = mappos(state.pos);

				// Add to the list of possible solutions
				newfoundchainlist->next = result;
				result = newfoundchainlist;
			}

			// terminate this path, explore other paths
			setmappos(state.pos, state.pipecode);

			// backtrack
			state = pop();
		}
	} while (statestack_top > 0); 

	
	return result;
}


// Return the outbound direction of a pipe
struct direction getoutboundpipedirection(struct pos current)
{
	switch (mappos(current)) {
		case EFF:    
			if (mappos(adddir(current, DIR_SOUTH)) == DOT) return DIR_SOUTH;
			if (mappos(adddir(current, DIR_EAST )) == DOT)  return DIR_EAST;
			break;
 		case SEVEN:
			if (mappos(adddir(current, DIR_SOUTH)) == DOT) return DIR_SOUTH;
			if (mappos(adddir(current, DIR_WEST )) == DOT) return DIR_WEST;
			break;
 		case ELL:
			if (mappos(adddir(current, DIR_NORTH)) == DOT) return DIR_NORTH;
			if (mappos(adddir(current, DIR_EAST )) == DOT) return DIR_EAST;
			break;
 		case JEY:
			if (mappos(adddir(current, DIR_NORTH)) == DOT) return DIR_NORTH;
			if (mappos(adddir(current, DIR_WEST )) == DOT) return DIR_WEST;
			break;
 		case DOT:
			break;
 		case HASH:
			break;
 		case HOR:
			if (mappos(adddir(current, DIR_EAST )) == DOT) return DIR_EAST;
			if (mappos(adddir(current, DIR_WEST )) == DOT) return DIR_WEST;
			break;
 		case VERT:
			if (mappos(adddir(current, DIR_NORTH)) == DOT) return DIR_NORTH;
			if (mappos(adddir(current, DIR_SOUTH)) == DOT) return DIR_SOUTH;
			break;
		default: error ("Unexpected code on position %zu, %zu\n", current.row, current.col); 
	}
	// We know 0,0 is never a . field, so we can use this as a not-found indicator in this function
	error ("Asking for neighbourdot for non-pipe field\n");
	return DIR_NORTH;
}

// Because of the setup, we know that line ends don't leave the grid. So we don't validate the boundaries
// Returns 1 when the position row, col is the start of a pipe: at
// the exit-points of a pipe must be a DOT
int isend(struct pos pos)
{
	switch (mappos(pos)) {
		case EFF: return mappos(adddir(pos, DIR_EAST )) == DOT || mappos(adddir(pos, DIR_SOUTH)) == DOT;
 		case SEVEN: return mappos(adddir(pos, DIR_WEST )) == DOT || mappos(adddir(pos, DIR_SOUTH)) == DOT;
 		case ELL: return mappos(adddir(pos, DIR_EAST )) == DOT || mappos(adddir(pos, DIR_NORTH)) == DOT;
 		case JEY: return mappos(adddir(pos, DIR_WEST )) == DOT || mappos(adddir(pos, DIR_NORTH)) == DOT;
 		case DOT: return 0;
 		case HASH: return 0;
 		case HOR: return mappos(adddir(pos, DIR_EAST )) == DOT || mappos(adddir(pos, DIR_WEST )) == DOT;
 		case VERT: return mappos(adddir(pos, DIR_NORTH)) == DOT || mappos(adddir(pos, DIR_SOUTH)) == DOT;
		default: error ("Unexpected code on position %zu, %zu\n", pos.row, pos.col); return 0;
	}
}

// Scan the map and identify the chains of pipes that are already in the map
void populatechains()
{
	for (size_t row = 0; row < map_maxrows; row++)
		for (size_t col = 0; col < map_maxcols; col++) {
			struct pos pos = { row, col };

			// Pipes are found by finding an end-point
			if (!isend(pos)) continue;


			// See if this endpoint is already in the list
			// This is caused when another pipe has been found, where
			// that endpoint appears later
			if (findinchainlist(pos) != NULL) continue;

			// Find the outbound direction of this endpoint
			struct direction initoutbounddir = getoutboundpipedirection(pos);

			// Setup a new chain of pipe elements
			struct chainlist* newchainlist = malloc(sizeof *newchainlist);
			if (!newchainlist) error ("Out of memory\n");

			// Set the start point
			newchainlist->ends[0].direction = initoutbounddir;
			newchainlist->ends[0].pos = pos;
			// Found chainlist can only be constructed when all chainlist in the map are known
			// Therefore this must be filled later
			newchainlist->ends[0].foundchainlist = NULL;

			// So this is the inbound direction (opposite of the outbound direction)
			struct direction dir = followpipe(pos, negdir(initoutbounddir));

			// We need to keep the previous position, this will become the last position
			// that has a pipe (the pos position will be in open space (a .)
			struct pos previouspos = pos;
			while (mappos(pos) != DOT) {
			
				previouspos = pos;
				pos = adddir(pos, dir);
				dir = followpipe(pos, dir);
			}

			// Points to 
			newchainlist->ends[1].pos = previouspos;
			newchainlist->ends[1].direction = dir;
			// Found chainlist can only be constructed when all chainlist in the map are known
			// Therefore this must be filled later
			newchainlist->ends[1].foundchainlist = NULL;


			// Append to the list
			newchainlist->next = chainlist;
			chainlist = newchainlist;

		}
}

// Returns 1 when there is at least one point in fcl1 and fcl2 that is identical
int overlaps(struct foundchainlist *fcl1, struct foundchainlist *fcl2)
{

	// Don't include the start and end-position here, only the fill positions
	for (size_t pos1cnt = 1; pos1cnt < fcl1->points_count - 1; pos1cnt++)
		for (size_t pos2cnt = 1; pos2cnt < fcl2->points_count - 1; pos2cnt++) {
			if (samepos(fcl1->points[pos1cnt].pos, fcl2->points[pos2cnt].pos))
				return 1;
		}
	return 0;
}

// returns 1 when all of the chains in the list otherchains have at least one point in common
// with singlechain
int overlapswithall (struct foundchainlist * singlechain, struct foundchainlist* otherchains)
{
	if (otherchains == NULL) return 0;
	for (;otherchains; otherchains = otherchains->next)
		if (!overlaps(singlechain, otherchains))
			return 0;
	return 1;
}

// Check all chainlists and for overlaps in the foundchainlist
// When such overlap is found, then this foundchainlist cannot be realized
// because some other pipe must be drawn here --> remove from the list
void removealloverlaps()
{
	for (struct chainlist* cl = chainlist; cl; cl = cl->next) {
		for (int i = 0; i < 2; i++) {
			for (struct foundchainlist **fcl = &cl->ends[i].foundchainlist; *fcl ; ) {
				if (overlapswithall(*fcl, cl->ends[1-i].foundchainlist)) {
					struct foundchainlist *delfcl = *fcl;
					*fcl = (*fcl)->next;
					free(delfcl);
				}
				else
					fcl =&(*fcl)->next;
			}
		}
	}
}

void paintfoundchainlist(struct foundchainlist* fcl)
{
	for (size_t i = 0 ; i < fcl->points_count; i++) 
		setmappos(fcl->points[i].pos, fcl->points[i].pipecode);
}

// Check all foundchainlist in each chainlist
// When there is only one chainfoundlist, then we have no
// alternatives --> this chain must be selected and can
// be drawn on the map permanently
int paintallmandatory()
{
	int painted = 0;
	for (struct chainlist* cl = chainlist; cl; cl = cl->next) {
		for (int i = 0; i < 2; i++) {
			struct foundchainlist *fcl = cl->ends[i].foundchainlist;
			if (fcl && fcl->next == NULL) {
				paintfoundchainlist(fcl);
				painted = 1;
			}
		}
	}
	return painted;
}


#define DSF_STACK_MAX 100
struct chainlist* dsf_stack[DSF_STACK_MAX];
struct foundchainlist* dsf_chosen[DSF_STACK_MAX]; // Path chosen to leave dsf_stack[i]
size_t dsf_stack_top = 0;

// CLAUDE addition: this test was missing
// Returns 1 when fcl crosses one of the first count chosen paths
int overlapschosen(struct foundchainlist* fcl, size_t count)
{
	for (size_t i = 0; i < count; i++)
		if (overlaps(fcl, dsf_chosen[i])) return 1;
	return 0;
}


// Number of open cells filled by the chosen paths (start and end are existing pipes)
size_t countchosencells()
{
	size_t count = 0;
	for (size_t i = 0; i < dsf_stack_top; i++) count += dsf_chosen[i]->points_count - 2;
	return count;
}

// Simple recursive depth-first search
int dsf(struct chainlist* dsf_chainlist, int entryindex)
{

	if (dsf_chainlist == chainlist && dsf_stack_top > 0) {
		// We've gone full circle! but did we visit all chainlist elements? Let check
		// CLAUDE: include check to see that all paths also fill all open cells
		return entryindex == 0 && dsf_stack_top == countchainlist() && countchosencells() == countdotsinmap();
	}

	// Looping, but not to chainlist!
	for (size_t i = 0; i < dsf_stack_top; i++)
		if (dsf_stack[i] == dsf_chainlist) {
			return 0;
		}

	if (dsf_stack_top == DSF_STACK_MAX) error ("DSF: stack overflow\n");
	dsf_stack[dsf_stack_top++] = dsf_chainlist;

	// CLAUDE SOLUTION that solves single element chains, where the entrypos does not decide if it
	// should use ends[1] or ends[0], because the begin and end position are identical in that scenario
	// struct foundchainlist* fcl = samepos(dsf_chainlist->ends[0].pos, entrypos) ? dsf_chainlist->ends[1].foundchainlist : dsf_chainlist->ends[0].foundchainlist;
	struct foundchainlist* fcl = dsf_chainlist->ends[1 - entryindex].foundchainlist;

	while (fcl) {
		// CLAUDE: additional test: if the selected fcl overlaps with previous selected, then
		// this is not a valid selection. In order to make the overlapchosen function work,
		// the fcl must also be put to the stack.

		// if (dsf(fcl->chainlist, fcl->end)) {
		dsf_chosen[dsf_stack_top - 1] = fcl;
		if (!overlapschosen(fcl, dsf_stack_top - 1) && dsf(fcl->chainlist, fcl->endindex)) {
			paintfoundchainlist(fcl);
			if (dsf_stack_top == 0) error ("DSF: stack underflow (1)\n");
			dsf_stack_top--;
			return 1;
		}
		fcl = fcl->next;
	}
	if (dsf_stack_top == 0) error ("DSF: stack underflow (1)\n");
	dsf_stack_top--;
	return 0;
}
	

void fillusingtemplates()
{
	int updates;
	do {
		updates = 0;
		for (size_t row = 0; row < map_maxrows; row++) {
			for (size_t col = 0; col < map_maxcols; col++) {
				char out = evalpos((struct pos) {row, col})->out;
				if (mappos((struct pos) { row, col }) != HASH && out != DOT && out != mappos((struct pos) { row, col}))  {
					setmappos((struct pos ) { row, col }, out);
					updates = 1;
				}
			}
		}
	} while (updates);
}

// Free all memory
void freestructures()
{
	for (struct chainlist **cl = &chainlist; *cl ; ) {
		struct chainlist *delcl = *cl;
		*cl = (*cl)->next;
		for (int i = 0; i < 2; i++) {
			for (struct foundchainlist** fclp = &delcl->ends[i].foundchainlist; *fclp; ) {
				struct foundchainlist *fcl = *fclp;
				*fclp = (*fclp)->next;
				free(fcl);
			}
		}
		free(delcl);
	}
}
unsigned long calctotalcost()
{
	unsigned long totalcost = 0;
	for (size_t row = 0; row < map_maxrows; row++) 
		for (size_t col = 0; col < map_maxcols; col++) 
			totalcost += costtable[getindex(mappos((struct pos) {row,col}))] * (1 + row + 1000 * col);
	return totalcost;
}


int main()
{
	readmap();
	fillusingtemplates();

	printf ("Total cost = %lu\n", calctotalcost());


	chainlist = NULL;
	int loopcount = 0;
	while(countdotsinmap() && loopcount++ < 20) {
		fillusingtemplates();
	
		// Claude found this: when this fill populates all remaining stuff, then
		// there will be no chainlists
		if (!countdotsinmap()) break;

		// Populate all known chains so far
		populatechains();



		// This must be done after populate chains, because of ordering
		// Base on populated chains, calculate all possible connection paths from each chain end 
		// These are typically short
		for (struct chainlist* cl = chainlist; cl; cl = cl->next) {
			for (int i = 0; i < 2; i++)
				cl->ends[i].foundchainlist = findpath(cl->ends[i].pos, cl->ends[i].direction);
		}

		// CLAUDE With one chain left, both ends share the same paths, so all would be removed
		// removealloverlaps();
		if (chainlist && chainlist->next)
			removealloverlaps();

		// This fills all paths that are known, because there are no alternatives
		// Returns 0 when no known paths in the set
		//if (!paintallmandatory()) {
		// CLAUDE correction --> if there is no chainlist , we shouldn't go here.
		if (chainlist && !paintallmandatory()) {

			// When there are no known paths left, a depth first search
			// Will eliminate the remainder
			dsf(chainlist, 0);
		}

		// Note that no attempt has been made to fix the chainlist and foundchainlist administration
		// when the connecting pipes are drawn. 
		// instead we wil forget the administration and rebuild in a next iteration using populatechains() and findpath()

		freestructures();

	}

	printf ("Total cost complete = %lu\n", calctotalcost());

	for (size_t row = 0; row < map_maxrows; row++)
		free(map[row]);
	free(map);
		
	return 0;
}
