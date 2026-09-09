#include<stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_LINES   250

int main(int argc, char* argv[])
{
	char *lines[MAX_LINES];
	char line[1000];
	int linecount = 0;
	while (fgets(line, sizeof line, stdin) != NULL) {
		lines[linecount++] = strdup(line);
	}

	int posx = strchr(lines[0], '|') - lines[0];
	int posy = 0;

	int dirx = 0;
	int diry = 1;

	char charfound[100];
	int foundindex = 0;
	int stepcount = 0;

	while (lines[posy][posx] != ' ') {
		stepcount++;
		posx += dirx;
		posy += diry;

		if (lines[posy][posx] == '+') {
			switch(dirx*2 + diry) {
				case -2:
				case 2: // going from following - to following |
					if (lines[posy-1][posx] == '|') 
						diry = -1;
					else
						diry = 1;
					dirx = 0;
					break;
				case 1:
				case -1:
					// going from following | to following -
					if (lines[posy][posx-1] == '-') 
						dirx = -1;
					else
						dirx = 1;
					diry = 0;
					break;
					break;
			}
		}
		if (!strchr(" +-|", lines[posy][posx])) {
			charfound[foundindex++] = lines[posy][posx];
			charfound[foundindex] = 0;
		}
	}
	printf ("found: %s\n", charfound);
	printf ("Steps: %d\n", stepcount);

	return 0;
}
