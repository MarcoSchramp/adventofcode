#include<stdlib.h>
#include<stdio.h>

#include "marco.h"

#define BASETIME 60
#define WORKERS	5

struct depend;
struct worker;
	
struct node {
	char c;
	int done;
	int duration;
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

typedef struct worker {
	int id;
	int finishtime;
	struct node* node;
	struct worker* next;
} worker_type;


int nodelistcmp(nodelist_type *left, nodelist_type* right)
{
	return left->node->c <= right->node->c;
}
MERGESORT(nodelist_type, nodelistcmp)

// Put available workers first, when allo workers are busy, then first to come available
int workerlistcmp(worker_type* left, worker_type* right)
{
	if (left->node == NULL) return 0;
	if (right->node == NULL) return 1;
	return left->finishtime <= right->finishtime;
}

MERGESORT(worker_type, workerlistcmp)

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
	node->duration = c - 'A' + BASETIME + 1;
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

	struct worker *workers =  NULL;
	for (int i =0; i < WORKERS; i++) {
		struct worker *new = malloc (sizeof *new);
		new->id = i;
		new->node = NULL;
		new->finishtime = 0;
		new->next = workers;
		workers = new;
	}

	// re use line buffer
	int lastfinishtime = 0;
	struct worker* activeworker = workers;
	while(activeworker->node || firstnodes) {


		// Mark the last finish time
		if (activeworker->node)
			lastfinishtime = activeworker->finishtime;
		if(activeworker->node) {
			activeworker->node->done = 1;

			// Add the nodes that have come available
			struct nodelist* next = getnext(activeworker->node->c);
			mergenodelist(&firstnodes, next);
			freenodelist(next);
		}

		// Order the list for the next available job
		firstnodes = nodelist_type_sortlist(firstnodes); // May return NULL if there are no jobs to pick up

		if (firstnodes) {

			struct nodelist* first = firstnodes;
			firstnodes = firstnodes->next;
			
			// Make worker active and set finish time
			activeworker->finishtime = lastfinishtime + first->node->duration;
			activeworker->node = first->node;


			// remove from list
			free(first);
		}
		else {
			// Make worker idle
			workers->node = NULL;
		}

		// Find the worker that needs get this assignment
		workers = worker_type_sortlist(workers);
		activeworker = workers;
		struct worker* inactiveworker = workers;

		while (inactiveworker && inactiveworker->node) inactiveworker = inactiveworker->next;

		// If there are nodes, but all active workers are occupied, then the active worker must become the first to complete
		// If there are nodes, but (at least) one active worker is not occupied, then this becomes the next active worker
		// If there are no nodes, then the active worker must be the worker that completes first
		// else the active worker must become the first worker to finish his task
		if (firstnodes != NULL && inactiveworker) 
			activeworker = inactiveworker;


	} 

	printf ("Finished at %d\n", lastfinishtime);

	return 0;
}
