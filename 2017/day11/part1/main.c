#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFLEN 100000

int distance(int x, int y)
{
	// solve along ns & ne-sw
	int n1 = (x - y) / 2;
	int n2 = y;
	int dist1 = abs(n1) + abs(n2);

	// solve along ns & nw-se
	n1 = (x + y) / 2;
	n2 = -y;
	int dist2 = abs(n1) + abs(n2);

	// solve along nwse and nesw
	n1 = (x + y) /2;
	n2 = (y - x) / 2;
	int dist3 = abs(n1) + abs(n2);


	int dist = dist1 < dist2 ? dist1 : dist2;
	dist = dist < dist3 ? dist : dist3;
	return dist;
}

int main(int argc, char* argv[])
{
	int x = 0;
	int y = 0;
	char *buffer = malloc (BUFLEN);
	fgets(buffer, BUFLEN, stdin);
	int maxdistance = 0;

	for(char *t = strtok(buffer, ",\n"); t; t = strtok(NULL, ",\n")) {
		if (strcmp(t, "n") == 0) x += 2;
		if (strcmp(t, "ne") == 0) { x += 1; y +=1; };
		if (strcmp(t, "se") == 0) { x -= 1; y +=1; };
		if (strcmp(t, "s") == 0) x -= 2;
		if (strcmp(t, "nw") == 0) { x += 1; y -=1; };
		if (strcmp(t, "sw") == 0) { x -= 1; y -=1; };
		int d = distance(x,y);
		maxdistance = d > maxdistance ? d : maxdistance;
	}

	int dist = distance(x, y);
	
	printf ("end distance = %d\n", dist);
	printf ("max distance = %d\n", maxdistance);

	return 0;
}
