#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIR_MAX 4

struct light {
	// Identifier of the light
	long id;
	// Array with identifiers on neighbour (4 maximum, since we're in a grid)
	long neighbour[DIR_MAX];
	int neighbourcount;
	// Position in a grid. The proces must determine these positions.
	// When not determined, x and y contain -1
	int x;
	int y;
};

#define GRIDWIDTH	80
#define LIGHT_MAX 	(GRIDWIDTH*GRIDWIDTH)
#define SPLITPOINT_MAX 10

// Note light = 0 is not a light. This will be used to note the absense of a connection
// Assumed a highest light-id. Not all lights are used!
struct light lights[LIGHT_MAX];

// The lights will be placed in this grid
struct light* lightgrid[GRIDWIDTH][GRIDWIDTH];

// During buildup: set up a light in the lights array.
void addneighbour(long lightid, long neighbourlightid)
{
	struct light* light = &lights[lightid];
	light->id = lightid;
	light->x = light->y = -1;

	// ignore duplicates
	for (int i = 0; i < light->neighbourcount; i++)
		if (light->neighbour[i] == neighbourlightid)
			return;

	// validate for boundary
	if (light->neighbourcount == DIR_MAX) {
		fprintf(stderr, "More than 4 connections to light %ld\n", lightid);
		exit(EXIT_FAILURE);
	}

	light->neighbour[light->neighbourcount++] = neighbourlightid;
}

// Split a string in place by putting \0 on separator charactes. 
// The array splitpoints is filled with the starting character of each string
// This behavior is similar to strtok, but strtok skips repeated separators 
// and this implemenation doesn't do that.
size_t split(char *s, char sep, char** splitpoints, size_t splitpointssize)
{
	// First split always at the start
	size_t splitcount = 0;
	splitpoints[splitcount++] = s;
	for (; *s; s++)
		if (*s == sep) {
			*s = 0;
			if (splitcount >= splitpointssize) { fprintf(stderr, "Split buffer not big enough\n"); exit (EXIT_FAILURE); }
			splitpoints[splitcount++] = s + 1;
		}
	return splitcount;
}


// This is used to find the neigbour below top
// Because the top reference is in a completely filled line and all lines above are also
// completely filled, there is only one neighbour available that has not been assigned a position
// So that's the one to return
struct light* findunassignedneighbourlight(struct light* top)
{
	for (int i = 0 ; i < top->neighbourcount; i++) {
		struct light* potentialneighbour = &lights[top->neighbour[i]];

		if (potentialneighbour->x < 0)
			return potentialneighbour;
	}
	return NULL;
}

// This is used to find a neighbour of light when building the top row.
// This neighbour cannot have 4 neighbours (toprow has 2 or 3 neighbours)
struct light* findunassignedtoprowlight(struct light* light)
{
	for (int i = 0 ; i < light->neighbourcount; i++) {
		struct light* potentialneighbour = &lights[light->neighbour[i]];
		// Toprow must have neighbourcount of 2 or 3 
		if (potentialneighbour->neighbourcount < 4 && potentialneighbour->x < 0) {
			return potentialneighbour;
		}
	}
	return NULL;
}
		
// By putting the array in a structure, C will consider the array no longer as a pointer
// but will include this in the size of the structure 
// This can then be used to pass and return structures by value
typedef struct matrix_struct { int m[2][2]; } matrix;
typedef struct vector_struct { int v[2]; } vector;

// Some basic vector/matrix operations: multiply, add, substract and equality.
matrix mult_MM(matrix M1, matrix M2)
{
	matrix out;
	out.m[0][0] = M1.m[0][0]*M2.m[0][0] + M1.m[0][1]*M2.m[1][0];
	out.m[0][1] = M1.m[0][0]*M2.m[0][1] + M1.m[0][1]*M2.m[1][1];
	out.m[1][0] = M1.m[1][0]*M2.m[0][0] + M1.m[1][1]*M2.m[1][0];
	out.m[1][1] = M1.m[1][0]*M2.m[0][1] + M1.m[1][1]*M2.m[1][1];
	return out;
}

vector mult_MV(matrix M, vector V)
{
	vector out;
	out.v[0] = M.m[0][0]*V.v[0] + M.m[0][1]*V.v[1];
	out.v[1] = M.m[1][0]*V.v[0] + M.m[1][1]*V.v[1];
	return out;
}

vector add_VV(vector V1, vector V2)
{
	vector out;
	out.v[0] = V1.v[0] + V2.v[0];
	out.v[1] = V1.v[1] + V2.v[1];
	return out;
}
vector sub_VV(vector V1, vector V2)
{
	vector out;
	out.v[0] = V1.v[0] - V2.v[0];
	out.v[1] = V1.v[1] - V2.v[1];
	return out;
}
int equal_VV(vector V1, vector V2)
{
	return V1.v[0] == V2.v[0] && V1.v[1] == V2.v[1];
}

void readdata()
{
	char *line = NULL;
	size_t linesize = 0;
	while (getline(&line, &linesize, stdin) != -1) {
		for (char* c = line; *c; c++)
			if (*c == '\n' || *c == '\r') *c = '\0';

		char* splitpoints[SPLITPOINT_MAX];
		size_t splitcount = split(line, '-', splitpoints, SPLITPOINT_MAX);
		if (splitcount < 2) {	
			fprintf(stderr, "Expected - separator\n");
			exit(EXIT_FAILURE);
		}

		char *checkpoint;
		long firstid = strtol(splitpoints[0], &checkpoint, 10);
		if (checkpoint == splitpoints[0] || *checkpoint) { 
			fprintf(stderr, "Unexpected input or no ID before -\n");
			exit(EXIT_FAILURE);
		}
		if (firstid <= 0 || firstid >= LIGHT_MAX) {
			fprintf(stderr, "Light number not in range(%ld)\n", firstid);
			exit(EXIT_FAILURE);
		}
		
		// Re-use splitpoints array!
		splitcount = split(splitpoints[1], ',', splitpoints, SPLITPOINT_MAX);

		for (int i = 0; i  < splitcount; i++) {

			long connectedid = strtol(splitpoints[i], &checkpoint, 10);
			if (checkpoint == splitpoints[i] || *checkpoint) { 
				fprintf(stderr, "Unexpected input\n");
				exit(EXIT_FAILURE);
			}
			if (connectedid <= 0 || connectedid >= LIGHT_MAX) {
				fprintf(stderr, "Light number not in range(%ld)\n", firstid);
				exit(EXIT_FAILURE);
			}
			addneighbour(firstid, connectedid);
			addneighbour(connectedid, firstid);
		}
	}
}

int main()
{
	readdata();
	// The grid is square,
	// Find first corner (this becomes NW corner), a corner has only 2 connectors
	int nw = 0;
	for (; nw < LIGHT_MAX; nw++) 
		if (lights[nw].neighbour[0] && lights[nw].neighbour[1] && !lights[nw].neighbour[2] && !lights[nw].neighbour[3])
			break;
	if (nw == LIGHT_MAX) {
		fprintf (stderr, "Cannot find a corner");;
		return EXIT_FAILURE;
	}


	// Assign the first corner to the NE location in the grid
	lightgrid[0][0] = &lights[nw];
	int x = 0;
	int y = 0;
	lightgrid[0][0]->x = 0;
	lightgrid[0][0]->y = 0;

	// First get the toprow in place
	struct light* toprowlight;
	while ((toprowlight = findunassignedtoprowlight(lightgrid[x][0]))) {
		if (x + 1 >= GRIDWIDTH) {
			fprintf(stderr, "Grid too big %d\n", x);
			return EXIT_FAILURE;
		}
		lightgrid[++x][0] = toprowlight;
		toprowlight->x = x;
		toprowlight->y = y;
		// Check for another corner
		if (toprowlight->neighbourcount == 2)
			break;
	}
	int gridwidth = x + 1;
	y++; 

	// Here we assume that the grid will be square. This is one of the premisses of the puzzle
	for (y = 1; y < gridwidth; y++) 
		for (x = 0; x < gridwidth; x++) {
			struct light* toplight = lightgrid[x][y-1];
			struct light* bottomlight = findunassignedneighbourlight(toplight);
			if (!bottomlight) {
				fprintf (stderr, "Cannot find neighbouring light\n");
				return EXIT_FAILURE;
			}
			lightgrid[x][y] = bottomlight;

			// Assign x and y on light for ease of use later
			// Also: zero of positive x is used to test if a light has been placed on the grid.
			bottomlight->x = x;
			bottomlight->y = y;
		}
		
	// We know the square size, which must have a center
	// Display the light id of the center light
	int middle = gridwidth / 2;
	printf ("Middle id = %ld\n", lightgrid[middle][middle]->id);


	// Part two: determine the orientation of the real grid and calculate the position
	// of light 2026
	// The orientation of lights 1,2 and 3 is given as puzzle input
	// Setup some basic matrices
	matrix unit = {{{1, 0}, {0, 1}}}; // The unit operation (no transformation)
	matrix mirrormatrix = {{{1, 0}, {0, -1}}}; // Mirror operator
	matrix rotationmatrix = {{{ 0, 1 }, {-1, 0}}}; // Rotate operator

	// From the assignment
	// The grid must be aligned in such a way that lights 1, 2 and 3 are in these positions
	vector targetlights[] = {{{ 47, 30 }}, {{ 29, 59 }}, {{ 56, 35 }}};


	// Start without rotation and mirroring
	matrix M = unit;
	
	// Note that we don't have to rotate/miror the entire grid,
	// just the 3 reference lights and the light of interest
	const int lightofinterest = 2026;

	// There are only two mirror states
	for (int mirror = 0; mirror < 2; mirror++)  {

		// There are 4 rotations possible
		for (int dir = 0; dir < DIR_MAX; dir++) {

			// Rotate rotation 90 degrees
			M = mult_MM(rotationmatrix, M);

			// Test lights with id 1,2,3
			int found = 1;

			// Hold the translation vector determined for light with ID = 1
			vector translation;
			for (int lightid = 1 ; lightid <=3 ; lightid++) {
				// Make light into a vector
				vector light = {{ lights[lightid].x, lights[lightid].y }};

				// Rotate
				light = mult_MV(M, light);


				// Determine the translation needed to the associated target
				vector tmptranslation = sub_VV(light, targetlights[lightid - 1]);

				// For light ID the transation is determined
				// The other lights must have the same translation!
				if (lightid == 1)
					translation = tmptranslation;
				else 
					found = found && equal_VV(translation, tmptranslation);
				
			}
			if (found) {
				// All 3 lights used for alignment have the same translation/rotation/mirror
				// Apply this to light 2026
				vector light = {{ lights[lightofinterest].x, lights[lightofinterest].y }};
				light = mult_MV(M, light);
				light = sub_VV(light, translation);
				printf ("Light %d is at %d,%d", lightofinterest, light.v[0], light.v[1]);
			}
		}
		// Mirror the matrix for the next round
		M = mult_MM(mirrormatrix, M);
	}
	

	return EXIT_SUCCESS;
		
}
