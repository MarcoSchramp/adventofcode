
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char initline[] = "^.^^^.^..^....^^....^^^^.^^.^...^^.^.^^.^^.^^..^.^...^.^..^.^^.^..^.....^^^.^.^^^..^^...^^^...^...^.";
//char initline[] = ".^^.^.^^^^";

char safechar = '.';
char trapchar = '^';

#ifdef PART2
int maxrows = 400000;
#else
int maxrows = 40;
#endif

int main (int argc, char *argv[])
{

	char *line = strdup(initline);
	int linelength = strlen (line);

	int safecount = 0;
	for (int i = 0; i < maxrows; i++) {
		for (int j = 0; j < linelength; j++)
			if (line[j] == safechar)
				safecount++;
		char *nextline = malloc(linelength + 1);
		nextline[linelength] = 0;
		for (int j =0; j < linelength; j++) {
			if (j == 0) {
				if (line[j+1] == trapchar)
					nextline[j] = trapchar;
				else
					nextline[j] = safechar;
			}
			else if (j == linelength - 1) {
				if (line[j-1] == trapchar)
					nextline[j] = trapchar;
				else
					nextline[j] = safechar;	
			}
			else if (line[j -1] != line[j+1])
				nextline[j] = trapchar;
			else
				nextline[j] = safechar;
		}
		free(line);
		line = nextline;
	}
	free(line);
	printf ("Number of safe: %d\n", safecount);
	return 0;
}
