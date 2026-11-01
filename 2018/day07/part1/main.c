#include<stdlib.h>
#include<stdio.h>

#include "marco.h"

struct depend;
	
struct node {
	char c;
	int done;
};

struct nodelist {
	struct node* node;
	struct nodelist* next;
};
typedef struct nodelist nodelist_type;

struct depend {
	struct node* before;
	struct node* next;
};

struct dependlist {
	struct depend* depend;
	struct dependlist* next;
};


int nodelistcmp(nodelist_type *left, nodelist_type* right)
{
	return left->node->c <= right->node->c;
}

MERGESORT(nodelist_type, nodelistcmp)

struct nodelist* nodelist = NULL;
struct dependlist* dependlist = NULL;

struct node* getnode(char c)
{
	for (struct nodelist *nl = nodelist; nl ; nl=nl->next)
		if (nl->node->c == c)
			return nl->node;

	struct nodelist* newnl = malloc(sizeof *newnl);
	struct node* node = malloc(sizeof *node);
	node->c = c;
	node->done = 0;
	newnl->node = node;
	newnl->next = nodelist;
	nodelist = newnl;
	return node;
}

struct depend* getdepend(char before, char next)
{
	struct node* beforenode = getnode(before);
	struct node* nextnode = getnode(next);
	for (struct dependlist* dp = dependlist; dp; dp = dp->next)
		if (dp->depend->before == beforenode && dp->depend->next == nextnode)
			return dp->depend;
	struct depend* dp = malloc(sizeof *dp);
	dp->before = beforenode;
	dp->next =nextnode;
	struct dependlist *dpl = malloc (sizeof *dpl);
	dpl->depend = dp;
	dpl->next = dependlist;
	dependlist = dpl;
	return dp;
}

struct nodelist* getbefore(char next)
{
	struct nodelist* result = NULL;
	
	for (struct dependlist* dl = dependlist; dl ; dl = dl->next)
		if (dl->depend->next->c == next) {
			struct nodelist* new = malloc(sizeof *new);
			new->next = result;
			result = new;
			new->node = dl->depend->before;
		}
	return result;
}

struct nodelist* getnext(char before)
{
	struct nodelist* result = NULL;
	
	for (struct dependlist* dl = dependlist; dl ; dl = dl->next)
		if (dl->depend->before->c == before) {
			struct nodelist* new = malloc(sizeof *new);
			new->next = result;
			result = new;
			new->node = dl->depend->next;
		}
	return result;
}

void freenodelist(struct nodelist* dl) {
	while (dl) {
		struct nodelist *d = dl;
		dl = dl->next;	
		free (d);
	}
}

void mergenodelist(struct nodelist** target, struct nodelist* source)
{
	for (struct nodelist *nl = source; nl; nl = nl->next) {
		if (nl->node->done == 0) {

			// Check if all prerequisits are done
			struct nodelist* prerequisits = getbefore(nl->node->c);
			int allmet = 1;
			for (struct nodelist* prenl = prerequisits ; prenl; prenl = prenl->next)
				allmet &= prenl->node->done;
			freenodelist(prerequisits);

			// This loop doesn't run when allmet == 0
			int found = 0;
			for (struct nodelist* targetnl = *target; targetnl && allmet; targetnl = targetnl->next) 
				found |= targetnl->node->c == nl->node->c;

			// found can only be one when allmet == 1
			if (!found ) {

				// Not in list 

				// allmet = 1 when all previous are done
				if (allmet) {
					struct nodelist* newnl = malloc(sizeof *newnl);
					newnl->next = *target;
					*target = newnl;
					newnl->node = nl->node;
				}
			}
		}
	}
}

struct nodelist* findfirstnodes()
{
	struct nodelist* resultnl = NULL;
	for (struct nodelist* nl = nodelist; nl; nl = nl->next) {
		struct nodelist* dl = getbefore(nl->node->c);
		if (!dl) {
			struct nodelist* newnl = malloc(sizeof *newnl);
			newnl->next = resultnl;
			resultnl = newnl;
			newnl->node = nl->node;
		}
		freenodelist(dl);
	}
	return resultnl;
}

char *printnodelist(struct nodelist* nodelist)
{
	static char nodestring[100][100];
	static int last = 0;

	last = (last + 1 ) % 100;
	char *buf= nodestring[last];

	for (struct nodelist* n = nodelist; n; n=n->next)
		*(buf++) = n->node->c;
	*(buf++) = 0;
	return nodestring[last];
}
	

int main()
{
	char line[100];
	while (fgets(line, sizeof line, stdin) != NULL) {
		char from;
		char to;
		sscanf(line, "Step %c must be finished before step %c can begin", &from, & to);
		getdepend(from, to);
	}

	struct nodelist* firstnodes = findfirstnodes();

	// re use line buffer
	char *buf = line;
	while(firstnodes) {
		// Order the list
		firstnodes = nodelist_type_sortlist(firstnodes);

		// take first node from list
		struct nodelist* first = firstnodes;

		// Mark as done
		first->node->done = 1;
		*(buf++) = first->node->c;

		// remove from list
		firstnodes = firstnodes->next;
	
		printf ("next = %c -->", first->node->c);


		struct nodelist* next = getnext(first->node->c);

		printf ("%s and %s makes ", printnodelist(firstnodes), printnodelist(next));
		mergenodelist(&firstnodes, next);
		printf ("%s\n", printnodelist(firstnodes));

		freenodelist(next);

		free(first);
	};
	// terminate with \0
	*(buf++) = 0;

	printf ("%s\n", line);

	return 0;
}
