#include<string.h>
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>


#define MAXMAZEHEIGHT 100
#define MAXNODES 11

char *maze[MAXMAZEHEIGHT];
int mazeheight = 0;
int mazewidth = 0;

// Since we're not recursing or parallel processing, this can be global
int *distancegrid[MAXMAZEHEIGHT];

// Nodes 0-9 + 1 extra for return (cannot be larger,since a number can only be 1 position
struct node {
	int x;
	int y;
} nodes [MAXNODES];

struct nodequeue {
	struct nodequeue* prev;
	int x;
	int y;
};

int distances[MAXNODES][MAXNODES];

struct nodequeue* nodequeuefirst;
struct nodequeue* nodequeuelast;

void push(int x, int y)
{
	struct nodequeue* q = malloc (sizeof *q);
	q->x = x;
	q->y = y;
	q->prev = NULL;
	if (nodequeuelast)
		nodequeuelast->prev = q;
	nodequeuelast = q;
	if (!nodequeuefirst)
		nodequeuefirst = q;
}

struct nodequeue * pop() 
{
	struct nodequeue *q = nodequeuefirst;
	if (q) {
		nodequeuefirst = q->prev;
		if (!nodequeuefirst)
			nodequeuelast = NULL;
	}
	return q;
}

void addnodequeue(int step, int x, int y)
{
	// check if on grid
	if (x < 0) return;
	if (x >= mazewidth) return;
	if (y < 0) return;
	if (y >= mazeheight) return;

	// Cannot move into walls
	if (maze[y][x] == '#') return;

	// Check if reached before with less steps
	if (distancegrid[y][x] <= step)
		return;
	distancegrid[y][x] = step;
	push(x,y);
}


// Returns mininum number of steps to get from a to b
int solvemaze(struct node* from, struct node* to)
{
	int stepcount = -1;
	for (int y = 0; y < mazeheight; y++)
		for (int x = 0; x < mazewidth; x++)
			distancegrid[y][x] = INT_MAX;
	distancegrid[from->y][from->x] = 0;
	push(from->x, from->y);
	struct nodequeue* q;
	while ((q = pop()) != NULL)
	{
		stepcount = distancegrid[q->y][q->x];
		addnodequeue(stepcount + 1, q->x + 1, q->y + 0);
		addnodequeue(stepcount + 1, q->x + 0, q->y + 1);
		addnodequeue(stepcount + 1, q->x - 1, q->y + 0);
		addnodequeue(stepcount + 1, q->x + 0, q->y - 1);
		int found = q->x == to->x && q->y == to->y;
		free(q);
		if (found)
			break;
	}
	// cleanup
	while ((q = pop()) != NULL)
	{
		free(q);
	}
	return stepcount;
}

int findshortest(int* order, int level, int maxnodes, int best)
{
	int sumatthislevel = 0;
	for (int i = 1; i < level; i++) {
		sumatthislevel += distances[order[i -1]][order[i]];
	}

	if (sumatthislevel >= best) {
		return best;
	}
	// Last node must be equal to last node of chain
	if (level == maxnodes && order[level -1] != level -1) {
		return INT_MAX;
	}
	if (level == maxnodes) {
		return sumatthislevel;
	}
	sumatthislevel = INT_MAX;
	for(int i = 0; i < maxnodes; i++) {
		int found = 0;
		for (int j = 0; j < level; j++)
			found |= order[j] == i;
		if (!found) {
			order[level] = i;
			int tmpsumatthislevel = findshortest(order, level + 1, maxnodes, best);
			if (sumatthislevel > tmpsumatthislevel)
				sumatthislevel = tmpsumatthislevel;
		}
	}
	return sumatthislevel;
			
}

int main(int argc, char* argv[])
{
	char line[200];
	memset(nodes, 0, sizeof nodes);

	while (fgets(line, sizeof line, stdin) != NULL) {
		maze[mazeheight] = strdup(line);
		mazewidth = strlen(line);
		distancegrid[mazeheight++] = malloc(mazewidth * sizeof (**distancegrid));
	}

	// very inefficient, but will do
	char *numlist = "0123456789";
	int maxnodes = 0;
	for (char *num = numlist; *num; num++)
		for(int y = 0; y < mazeheight; y++)
			for (int x = 0; x < mazewidth; x++)
				if (maze[y][x] == *num) {
					maxnodes = num - numlist + 1;
					nodes[maxnodes - 1].x = x;
					nodes[maxnodes - 1].y = y;
				}
	
	// Just lazy add addition node which is duplicate of node [0];
	nodes[maxnodes++] = nodes[0];

	for (int i =0; i < maxnodes - 1; i++)
		for(int j = i + 1; j < maxnodes; j++)
		{
			distances[i][j] = distances[j][i] = solvemaze(&nodes[i], &nodes[j]);
		}


	int order[MAXNODES];
	order[0] = 0;
	int d = findshortest(order, 1, maxnodes, INT_MAX);
	printf ("Shortest distance =  %d\n", d);

	return 0;
}
