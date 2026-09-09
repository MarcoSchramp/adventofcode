#include <stdio.h>
#include <stdlib.h>
#include "marco.h"

typedef struct node {
	struct node* next;
	int size;
	int used;
	int avail;
	int x;
	int y;
} node_t;

// sort on decending availability (most availability first)
int cmp_avail(struct node* n1, struct node* n2)
{
	return n2->avail < n1->avail;
}

MERGESORT(node_t, cmp_avail)


int main(int argc, char* argv[])
{
	struct node* list = NULL;
	char line[200];
	while (fgets(line, sizeof line, stdin)) {
		int size;
		int used;
		int avail;
		int x;
		int y;
		if (sscanf(line, "/dev/grid/node-x%d-y%d %dT %dT %d", &x, &y, &size, &used, &avail) == 5) {
			struct node* node = malloc(sizeof *node);
			node->size = size;
			node->used = used;
			node->avail = avail;
			node->x = x;
			node->y = y;

			node->next = list;
			list = node;
		}
	}
	int viable = 0;
	list = node_t_sortlist(list);
	for (node_t* usednode = list; usednode; usednode = usednode->next) {
		if (usednode->used > 0) {
			printf ("used = %d, avail = %d\n", usednode -> used, usednode->avail);
			// Count the nodes, stop counting when availability is not enough
			for(node_t* availnode = list; availnode && availnode->avail >= usednode->used; availnode = availnode->next) {
				if (availnode != usednode) {
					printf ("-->used = %d, avail = %d\n", availnode -> used, availnode->avail);
					viable++;
				}
			}
		}
	}


	printf ("total viable = %d\n", viable);

	return 0;
}
