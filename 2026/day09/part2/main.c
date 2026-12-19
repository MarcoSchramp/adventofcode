#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define MAP_MAXROWS 200
#define CHAIN_MAX 400
#define PATHLENGTH_MAX	100


char validchars[] = "F7LJ.#-|";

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
	struct pos ends[2]; // end[0] is start, end[1] is end...

	// For faster traversing this list
	struct chainlist* chainlist[2];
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
		if (line[strspn(line, validchars)] != 0) error ("Unexpected input on line %d\n", map_maxrows+1);
		if (map_maxrows == 0) map_maxcols = strlen(line);
		if (map_maxrows != 0 && map_maxcols != strlen(line)) error ("Map not rectangular on line \n", map_maxrows +1);


		// No need to allocate for terminating zero.

		// Assigning memory of linebuffer map
		map[map_maxrows++] = line;
		// Next readline() must allocate new read-buffer
		line =  NULL;
		line_size = 0;
		
	}
}

#define BLOCK 0
#define PIPE 1
#define OPEN 2
#define OPTIONS_MAX 3

struct eval { int north, east, south, west; char out; char* options; } evals [OPTIONS_MAX * OPTIONS_MAX * OPTIONS_MAX * OPTIONS_MAX /* 81 */] = {
//		N	E	S	W	out , 	options (favour anti-clockwise move)
	{	BLOCK,	BLOCK,	BLOCK,	BLOCK,	'.' ,	"" }, // Unreachable
	{	PIPE,	BLOCK,	BLOCK,	BLOCK,	'.' ,	"" }, // Not sure r .
	{	OPEN,	BLOCK,	BLOCK,	BLOCK,	'.' ,	"" },

	{	BLOCK,	PIPE,	BLOCK,	BLOCK,	'.' ,	"" }, // . (it's a dead end, does not connect with 2 others 
	{	PIPE,	PIPE,	BLOCK,	BLOCK,	'L' ,	"L" },
	{	OPEN,	PIPE,	BLOCK,	BLOCK,	'L' ,	"L" },

	{	BLOCK,	OPEN,	BLOCK,	BLOCK,	'.' ,	"" }, // It's a dead end
	{	PIPE,	OPEN,	BLOCK,	BLOCK,	'L' ,	"L" },
	{	OPEN,	OPEN,	BLOCK,	BLOCK,	'L' ,	"L" },

	{	BLOCK,	BLOCK,	PIPE,	BLOCK,	'.' ,	"" }, // It's a dead end)
	{	PIPE,	BLOCK,	PIPE,	BLOCK,	'|' ,	"|" },
	{	OPEN,	BLOCK,	PIPE,	BLOCK,	'|' ,	"|" }, // Creates a hole during expansion, but is valid during matching

	{	BLOCK,	PIPE,	PIPE,	BLOCK,	'F' ,	"F" },
	{	PIPE,	PIPE,	PIPE,	BLOCK,	'.' ,	"" }, // No T allowed
	{	OPEN,	PIPE,	PIPE,	BLOCK,	'F' ,	"F" },

	{	BLOCK,	OPEN,	PIPE,	BLOCK,	'F' ,	"F" },
	{	PIPE,	OPEN,	PIPE,	BLOCK,	'|' ,	"|" },
	{	OPEN,	OPEN,	PIPE,	BLOCK,	'.' ,	"|F" },

	{	BLOCK,	BLOCK,	OPEN,	BLOCK,	'.' ,	"" }, // It's a dead end
	{	PIPE,	BLOCK,	OPEN,	BLOCK,	'|' ,	"|" }, // Creates a hole during expansion, but is valid during matching
	{	OPEN,	BLOCK,	OPEN,	BLOCK,	'|' ,	"|" }, // Initiating a pipe, because there must be a pipe

	{	BLOCK,	PIPE,	OPEN,	BLOCK,	'F' ,	"F" },
	{	PIPE,	PIPE,	OPEN,	BLOCK,	'L' ,	"L" },
	{	OPEN,	PIPE,	OPEN,	BLOCK,	'.' ,	"LF" },

	{	BLOCK,	OPEN,	OPEN,	BLOCK,	'F' ,	"F" }, 
	{	PIPE,	OPEN,	OPEN,	BLOCK,	'.' ,	"L|" },
	{	OPEN,	OPEN,	OPEN,	BLOCK,	'.' ,	"|LF" } ,

//		N	E	S	W	out	options
	{	BLOCK,	BLOCK,	BLOCK,	PIPE,	'.' ,	"" }, // It's a dead end
	{	PIPE,	BLOCK,	BLOCK,	PIPE,	'J' ,	"J" },
	{	OPEN,	BLOCK,	BLOCK,	PIPE,	'J' ,	"J" },

	{	BLOCK,	PIPE,	BLOCK,	PIPE,	'-' ,	"-" },
	{	PIPE,	PIPE,	BLOCK,	PIPE,	'.' ,	"" }, // T not allowed
	{	OPEN,	PIPE,	BLOCK,	PIPE,	'-' ,	"-" },

	{	BLOCK,	OPEN,	BLOCK,	PIPE,	'-' ,	"-" }, // Createsa how during expansion, but is valid during matching
	{	PIPE,	OPEN,	BLOCK,	PIPE,	'J' ,	"J" },
	{	OPEN,	OPEN,	BLOCK,	PIPE,	'.' ,	"J-" },

	{	BLOCK,	BLOCK,	PIPE,	PIPE,	'7' ,	"7" },
	{	PIPE,	BLOCK,	PIPE,	PIPE,	'.' ,	"" }, // T not allowed
	{	OPEN,	BLOCK,	PIPE,	PIPE,	'7' ,	"7" },

	{	BLOCK,	PIPE,	PIPE,	PIPE,	'.' ,	"" }, // T not allowed
	{	PIPE,	PIPE,	PIPE,	PIPE,	'.' ,	"" }, // X not allowed
	{	OPEN,	PIPE,	PIPE,	PIPE,	'.' ,	"" }, // T not allowed

	{	BLOCK,	OPEN,	PIPE,	PIPE,	'7' ,	"7" }, 
	{	PIPE,	OPEN,	PIPE,	PIPE,	'.' ,	"" }, // T not allowed
	{	OPEN,	OPEN,	PIPE,	PIPE,	'7' ,	"7" },

	{	BLOCK,	BLOCK,	OPEN,	PIPE,	'7' ,	"7" },
	{	PIPE,	BLOCK,	OPEN,	PIPE,	'J' ,	"J" },
	{	OPEN,	BLOCK,	OPEN,	PIPE,	'.' ,	"J7" },

	{	BLOCK,	PIPE,	OPEN,	PIPE,	'-' ,	"-" },
	{	PIPE,	PIPE,	OPEN,	PIPE,	'.' ,	"" }, // T not allowed
	{	OPEN,	PIPE,	OPEN,	PIPE,	'-' ,	"-" },

	{	BLOCK,	OPEN,	OPEN,	PIPE,	'.' ,	"-7" },
	{	PIPE,	OPEN,	OPEN,	PIPE,	'J' ,	"J" },
	{	OPEN,	OPEN,	OPEN,	PIPE,	'.' ,	"J-7" },

//		N	E	S	W	out	options
	{	BLOCK,	BLOCK,	BLOCK,	OPEN,	'.' ,	"" }, // Dead end
	{	PIPE,	BLOCK,	BLOCK,	OPEN,	'J' ,	"J" }, // 
	{	OPEN,	BLOCK,	BLOCK,	OPEN,	'J' ,	"J" },

	{	BLOCK,	PIPE,	BLOCK,	OPEN,	'-' ,	"-"}, // valid during matching, but not valid during expansion
	{	PIPE,	PIPE,	BLOCK,	OPEN,	'L' ,	"L"},
	{	OPEN,	PIPE,	BLOCK,	OPEN,	'.' ,	"-L" },

	{	BLOCK,	OPEN,	BLOCK,	OPEN,	'-' ,	"-" },
	{	PIPE,	OPEN,	BLOCK,	OPEN,	'.' ,	"JL" },
	{	OPEN,	OPEN,	BLOCK,	OPEN,	'.' ,	"LJ-" },  // Not reached

	{	BLOCK,	BLOCK,	PIPE,	OPEN,	'7' ,	"7" },
	{	PIPE,	BLOCK,	PIPE,	OPEN,	'|' ,	"|" },
	{	OPEN,	BLOCK,	PIPE,	OPEN,	'.' ,	"7|" },

	{	BLOCK,	PIPE,	PIPE,	OPEN,	'F' ,	"F" },
	{	PIPE,	PIPE,	PIPE,	OPEN,	'.' ,	"" }, // T not allowed
	{	OPEN,	PIPE,	PIPE,	OPEN,	'F' ,	"F" },

	{	BLOCK,	OPEN,	PIPE,	OPEN,	'.' ,	"7F" },
	{	PIPE,	OPEN,	PIPE,	OPEN,	'|' ,	"|" },
	{	OPEN,	OPEN,	PIPE,	OPEN,	'.' ,	"7|F" },

	{	BLOCK,	BLOCK,	OPEN,	OPEN,	'7' ,	"7" },
	{	PIPE,	BLOCK,	OPEN,	OPEN,	'.' ,	"|J" },
	{	OPEN,	BLOCK,	OPEN,	OPEN,	'.' ,	"|J7" },  // Not reached

	{	BLOCK,	PIPE,	OPEN,	OPEN,	'.' ,	"F-" },
	{	PIPE,	PIPE,	OPEN,	OPEN,	'L' ,	"L"},
	{	OPEN,	PIPE,	OPEN,	OPEN,	'.' ,	"F-L" },

	{	BLOCK,	OPEN,	OPEN,	OPEN,	'.' ,	"-F7"},  // Not reached
	{	PIPE,	OPEN,	OPEN,	OPEN,	'.' ,	"L|J" },
	{	OPEN,	OPEN,	OPEN,	OPEN,	'.' ,	"FJ7L-|"}  // Not reached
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
		case 'F': return POS_F;
		case '7': return POS_7;
		case 'L': return POS_L;
		case 'J': return POS_J;
		case '.': return POS_DOT;
		case '#': return POS_HASH;
		case '-': return POS_MIN;
		case '|': return POS_PIPE;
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
	switch (getindex(mappos(current))) {
		case POS_F:    if (samedirection(dir, DIR_NORTH)) return DIR_EAST ; else return DIR_SOUTH;
 		case POS_7:    if (samedirection(dir, DIR_NORTH)) return DIR_WEST ; else return DIR_SOUTH;
 		case POS_L:    if (samedirection(dir, DIR_SOUTH)) return DIR_EAST ; else return DIR_NORTH;
 		case POS_J:    if (samedirection(dir, DIR_SOUTH)) return DIR_WEST ; else return DIR_NORTH;
 		case POS_DOT:  return dir;
 		case POS_HASH: error ("Cannot find direction on #\n"); break;
 		case POS_MIN:  return dir;
 		case POS_PIPE: return dir;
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

		// When arriving at a '.' or when the current state is exploring a list of possible next
		// pipe codes
		if (state.pipecode == '.' || state.nextpipecode) {
			if (state.nextpipecode == NULL) {
				// We have have not explored from this position before
				// so let's explore with the first option
				struct eval* eval = evalpos(state.pos);
				state.nextpipecode = eval->options;
				state.origdirection = state.direction;
			}
			if (*state.nextpipecode == '\0') {
				// We've reached all options and gotten nowhere, popback
				// Restore map with original value (possibly a '.')
				setmappos(state.pos, state.pipecode);

				// backtrack
				state = pop();
			}
			else {
				// Replace '.' with a code from the possibilities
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
			if (startchainlist != endchainlist) {
				struct foundchainlist* newfoundchainlist = malloc (sizeof *newfoundchainlist);
				newfoundchainlist->ends[0] = startpos;
				newfoundchainlist->ends[1] = state.pos;

				// Find the associated chains...
				newfoundchainlist->chainlist[0] = startchainlist;
				newfoundchainlist->chainlist[1] = endchainlist;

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


// Return the inbound direction of a pipe
struct direction getpipedirection(struct pos current)
{
	switch (getindex(mappos(current))) {
		case POS_F:    
			if (mappos(adddir(current, DIR_SOUTH)) == '.') return DIR_EAST;
			if (mappos(adddir(current, DIR_EAST )) == '.')  return DIR_SOUTH;
			break;
 		case POS_7:
			if (mappos(adddir(current, DIR_SOUTH)) == '.') return DIR_WEST;
			if (mappos(adddir(current, DIR_WEST )) == '.') return DIR_SOUTH;
			break;
 		case POS_L:
			if (mappos(adddir(current, DIR_NORTH)) == '.') return DIR_EAST;
			if (mappos(adddir(current, DIR_EAST )) == '.') return DIR_NORTH;
			break;
 		case POS_J:
			if (mappos(adddir(current, DIR_NORTH)) == '.') return DIR_WEST;
			if (mappos(adddir(current, DIR_WEST )) == '.') return DIR_NORTH;
			break;
 		case POS_DOT:
			break;
 		case POS_HASH:
			break;
 		case POS_MIN:
			if (mappos(adddir(current, DIR_EAST )) == '.') return DIR_WEST;
			if (mappos(adddir(current, DIR_WEST )) == '.') return DIR_EAST;
			break;
 		case POS_PIPE:
			if (mappos(adddir(current, DIR_NORTH)) == '.') return DIR_SOUTH;
			if (mappos(adddir(current, DIR_SOUTH)) == '.') return DIR_NORTH;
			break;
		default: error ("Unexpected code on position %zu, %zu\n", current.row, current.col); 
	}
	// We know 0,0 is never a . field, so we can use this as a not-found indicator in this function
	error ("Asking for neighbourdot for non-pipe field\n");
	return DIR_NORTH;
}
// Return the outbound direction of a pipe
struct direction getoutboundpipedirection(struct pos current)
{
	switch (getindex(mappos(current))) {
		case POS_F:    
			if (mappos(adddir(current, DIR_SOUTH)) == '.') return DIR_SOUTH;
			if (mappos(adddir(current, DIR_EAST )) == '.')  return DIR_EAST;
			break;
 		case POS_7:
			if (mappos(adddir(current, DIR_SOUTH)) == '.') return DIR_SOUTH;
			if (mappos(adddir(current, DIR_WEST )) == '.') return DIR_WEST;
			break;
 		case POS_L:
			if (mappos(adddir(current, DIR_NORTH)) == '.') return DIR_NORTH;
			if (mappos(adddir(current, DIR_EAST )) == '.') return DIR_EAST;
			break;
 		case POS_J:
			if (mappos(adddir(current, DIR_NORTH)) == '.') return DIR_NORTH;
			if (mappos(adddir(current, DIR_WEST )) == '.') return DIR_WEST;
			break;
 		case POS_DOT:
			break;
 		case POS_HASH:
			break;
 		case POS_MIN:
			if (mappos(adddir(current, DIR_EAST )) == '.') return DIR_EAST;
			if (mappos(adddir(current, DIR_WEST )) == '.') return DIR_WEST;
			break;
 		case POS_PIPE:
			if (mappos(adddir(current, DIR_NORTH)) == '.') return DIR_NORTH;
			if (mappos(adddir(current, DIR_SOUTH)) == '.') return DIR_SOUTH;
			break;
		default: error ("Unexpected code on position %zu, %zu\n", current.row, current.col); 
	}
	// We know 0,0 is never a . field, so we can use this as a not-found indicator in this function
	error ("Asking for neighbourdot for non-pipe field\n");
	return DIR_NORTH;
}

// Because of the setup, we know that line ends don't leave the grid. So we don't validate the boundaries
// Returns 1 when the position row, col is the start of a pipe: at
// the exit-points of a pipe must be a '.'
int isend(struct pos pos)
{
	switch (getindex(mappos(pos))) {
		case POS_F:    return mappos(adddir(pos, DIR_EAST )) == '.' || mappos(adddir(pos, DIR_SOUTH)) == '.';
 		case POS_7:    return mappos(adddir(pos, DIR_WEST )) == '.' || mappos(adddir(pos, DIR_SOUTH)) == '.';
 		case POS_L:    return mappos(adddir(pos, DIR_EAST )) == '.' || mappos(adddir(pos, DIR_NORTH)) == '.';
 		case POS_J:    return mappos(adddir(pos, DIR_WEST )) == '.' || mappos(adddir(pos, DIR_NORTH)) == '.';
 		case POS_DOT:  return 0;
 		case POS_HASH: return 0;
 		case POS_MIN:  return mappos(adddir(pos, DIR_EAST )) == '.' || mappos(adddir(pos, DIR_WEST )) == '.';
 		case POS_PIPE: return mappos(adddir(pos, DIR_NORTH)) == '.' || mappos(adddir(pos, DIR_SOUTH)) == '.';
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
			while (mappos(pos) != '.') {
			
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

// Returns 1 when at least one chain has a list of foundchainlist where all 
// foundchainlist have one point in common with single chain
// Exclude the end where singlechain is in
int overlapswithallboard (struct foundchainlist * singlechain)
{
	for (struct chainlist* cl = chainlist; cl; cl = cl->next) {
		for (int i = 0; i < 2; i++) {
			int is_it_me = 0;
			for (struct foundchainlist *fcl = cl->ends[i].foundchainlist; fcl ; fcl = fcl->next ) {
				if (fcl == singlechain) {
					// the singlechain is in the cl->ends[i].foundchainlist ,
					// But that's a useless chain to investigate --> skip
					is_it_me = 1;
					break;
				}
			}
			if (!is_it_me && overlapswithall(singlechain, cl->ends[i].foundchainlist)) {
				return 1;
			}
		}
	}
	return 0;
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
size_t dsf_stack_top = 0;

// Simple recursive depth-first search
int dsf(struct chainlist* dsf_chainlist, struct pos entrypos)
{

	if (dsf_chainlist == chainlist && dsf_stack_top > 0) {
		// We've gone full circle! but did we visit all chainlist elements? Let
		if (dsf_stack_top == countchainlist()) {
printf ("Round found!\n");
			return 1;
		}
printf ("Not all connected!\n");
		return 0;
		
	}

	// Looping, but not to chainlist!
	for (size_t i = 0; i < dsf_stack_top; i++)
		if (dsf_stack[i] == dsf_chainlist) {
			return 0;
		}

	if (dsf_stack_top == DSF_STACK_MAX) error ("DSF: stack overflow\n");
	dsf_stack[dsf_stack_top++] = dsf_chainlist;
	struct foundchainlist* fcl = samepos(dsf_chainlist->ends[0].pos, entrypos) ? dsf_chainlist->ends[1].foundchainlist : dsf_chainlist->ends[0].foundchainlist;
	while (fcl) {
		if (dsf(fcl->chainlist[1], fcl->ends[1])) {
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
				if (mappos((struct pos) { row, col }) != '#' && out != '.' && out != mappos((struct pos) { row, col}))  {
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
size_t countdotsinmap()
{
	size_t counter = 0;
	for (size_t row = 0; row < map_maxrows; row++)
		for (size_t col = 0; col < map_maxcols; col++)
			counter += mappos((struct pos) {row, col}) == '.';
	return counter;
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

		// Populate all known chains so far
		populatechains();



		// This must be done after populate chains, because of ordering
		// Base on populated chains, calculate all possible connection paths from each chain end 
		// These are typically short
		for (struct chainlist* cl = chainlist; cl; cl = cl->next) {
			for (int i = 0; i < 2; i++)
				cl->ends[i].foundchainlist = findpath(cl->ends[i].pos, cl->ends[i].direction);
		}

		removealloverlaps();

		// This fills all paths that are known, because there are no alternatives
		// Returns 0 when no known paths in the set
		if (!paintallmandatory()) {

			// When there are no known paths left, a depth first search
			// Will eliminate the remainder
			dsf(chainlist, chainlist->ends[0].pos);
		}

		// Note that no attempt has been made to fix the chainlist and foundchainlist administration
		// when the connecting pipes are drawn. 
		// instead we wil forget the administration and rebuild in a next iteration using populatechains() and findpath()

		freestructures();

	}

	printf ("Total cost complete = %lu\n", calctotalcost());
		
	return 0;
}
