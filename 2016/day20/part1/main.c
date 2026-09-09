
#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include"marco.h"

typedef struct range {
	struct range* next;
	uint32_t from;
	uint32_t to;
} range_t;


int range_t_cmp(range_t* left, range_t* right) {
	if (left->from < right->from)
		return 1;
	return 0;
}

MERGESORT(range_t, range_t_cmp)

int main(int argc, char* argv[])
{
	range_t* rangelist = NULL;
	char line[100];
	while (fgets(line, sizeof line, stdin) != NULL) {
		range_t* newrange = malloc(sizeof *newrange);
		newrange->next = rangelist;
		rangelist = newrange;
		sscanf(line, "%u-%u", &newrange->from, &newrange->to);
	}

	rangelist = range_t_sortlist(rangelist);

	for(range_t *r = rangelist; r && r->next; r = r->next) {
		while (r->next && r->to >= r->next->from - 1) {
			range_t *remove = r->next;
			// Note that the *remove may be a subset of *r
			r->to = r->to > remove->to ? r->to : remove->to;
			r->next = r->next->next;
			free(remove);
		}
			
	}
	printf ("First free = %u\n", rangelist->to + 1);

	uint32_t openstartip = 0;
	uint32_t freeipcount = 0;
	range_t *r;
	for(r = rangelist; r; r = r->next) {
		freeipcount += r->from - openstartip;
		if (r->to == UINT32_MAX)
			break;
		openstartip = r->to + 1;
	}
	// If we break because the last item allows 
	if (!r) {
		freeipcount += UINT32_MAX - openstartip;
	}
	printf ("Total IP space: %u\n", freeipcount);
		
	return 0;
}
