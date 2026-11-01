#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Huge memory hog! != 4MB

int sheet[MAX_SIZE][MAX_SIZE];

struct size {
	int left;
	int top;
	int width;
	int height;
};

struct patch {
	int id;
	struct size size;
};

struct patchlist {
	struct patch *patch;
	struct patchlist* next;
};


int main()
{
	struct patchlist* list = NULL;
	char line[1000];
	while (fgets(line, sizeof line, stdin) != NULL) {
		char* id      = strtok(line, "#@ ,:x\n");
		char* left    = strtok(NULL, "#@ ,:x\n");
		char* top     = strtok(NULL, "#@ ,:x\n");
		char* width   = strtok(NULL, "#@ ,:x\n");
		char* height  = strtok(NULL, "#@ ,:x\n");
		struct patch* patch = malloc(sizeof *patch);
		patch->id = atoi(id);
		patch->size.left = atoi(left);
		patch->size.top = atoi(top);
		patch->size.width = atoi(width);
		patch->size.height = atoi(height);

		struct patchlist* new = malloc(sizeof *new);
		new->next = list;
		new->patch = patch;
		list = new;
	}

	memset (sheet, 0, sizeof sheet);

	for (struct patchlist *pl = list; pl ; pl = pl->next ) {
		struct patch * p = pl->patch;
		for (int x = p->size.left; x < p->size.left+p->size.width; x++)
			for (int y = p->size.top; y < p->size.top+p->size.height; y++)
				sheet[x][y]++;
	
	}

	int count = 0;
	for (int x = 0; x < MAX_SIZE; x++)
		for (int y = 0; y < MAX_SIZE; y++)
			if (sheet[x][y] >= 2) count++;
	printf ("Count = %d\n", count);
	for (struct patchlist *pl = list; pl ; pl = pl->next ) {
		int maxoverlap = 0;
		struct patch * p = pl->patch;
		for (int x = p->size.left; x < p->size.left+p->size.width; x++)
			for (int y = p->size.top; y < p->size.top+p->size.height; y++)
				maxoverlap = sheet[x][y] < maxoverlap ? maxoverlap : sheet[x][y];
		if (maxoverlap == 1)
			printf("Sheet %d has no overlaps\n", p->id);
	}
		
	return 0;
}



