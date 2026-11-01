#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/*
 * A simple tool to easily page forward/backward through a file.
 * use the < and > to step back/forward in the file.
 * The output pauses on a line with at least 3 dashes
 * Useful for playback of simulations, where you wish to assess every step in a simulation 
 */

struct line {
	char* line;
	struct line* next;
	struct line* prev;
};


struct line* findnextpage(struct line* current)
{
	// Find separator line ---
	struct line* next = current->next;
	while (next && (!next->prev || !strstr(next->prev->line, "---"))) {
		next = next->next;	
	}
	if (next) {
		return next;
	}
	return current;
}

struct line* findprevpage(struct line* current)
{
	// Find separator line ---
	struct line* prev = current->prev;
	while (prev && prev->prev && !strstr(prev->prev->line, "---"))
		prev = prev->prev;	
	if (prev) return prev;
	printf ("No prev\n");
	return current;
}
		
int main(int argc, char* argv[])
{
	struct line* start = NULL;
	struct line* appendpoint = NULL;
	char line[1024];
	if (argc != 2) {
		printf ("%s <filename>\n", argv[0]);
		return 0;
	}
	FILE *filein = fopen(argv[1], "r");
	if (!filein) {
		perror(argv[1]);
		return 0;
	}
		

	while (fgets(line, sizeof line, filein)) {
		struct line* new = malloc (sizeof *new);
		new->prev = appendpoint;
		new->next =  NULL;
		new->line = strdup(line);
		if (start == NULL)
			start = new;
		else {
			appendpoint->next = new;
		}
		appendpoint = new;
	}
	fclose(filein);

	struct line* current = start;
	int c ;
	do {
		char line[100];
		if (fgets(line, sizeof line, stdin) == NULL) return 0;
		c = line[0];
		switch(c) {
			case '<':
				current = findprevpage(current); break;
			case '>':
			case '\n':
				current = findnextpage(current); break;
			case 's':
				current = start; break;
		}
				
		struct line* printline = current;
		while (printline && !strstr(printline->line, "---")) {
			printf ("%s", printline->line);
			printline = printline->next;
		}
	} while(1);
	return 0;
}
		

	
