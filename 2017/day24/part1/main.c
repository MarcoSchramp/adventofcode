#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node;

struct nodemesh {
	// An array of linked nodes (one size and the other size)
	// Nr. of elements can be variable --> NULL terminated array
	struct node* ones[10];
	struct node* twos[10];
};

struct node {
	int one;
	int two;

	// The mesh is needed to administrate the links
	struct nodemesh* mesh;
	int beststrong;
};

// Initially loaded into a simple linked list
struct nodelist {
	struct node* node;
	struct nodelist* next;
};

// A stack is used to control the path followed on the mesh
struct nodestackitem {
	struct node* node;
	struct nodestackitem* next;
};

struct nodestack {
	struct nodestackitem* first;
};

void push(struct nodestack* stack, struct node* node)
{
	struct nodestackitem *nsi = malloc(sizeof *nsi);
	nsi->next = stack->first;
	stack->first = nsi;
	nsi->node = node;
}

struct node* pop(struct nodestack* stack)
{
	if (stack->first == NULL) return NULL;
		
	struct nodestackitem* nsi = stack->first;
	stack->first = nsi->next;
	
	struct node* result = nsi->node;
	free(nsi);
	return result;
}

int instack(struct nodestack* stack, struct node* node)
{
	for (struct nodestackitem* nsi = stack->first; nsi; nsi = nsi->next)
		if (nsi->node == node)
			return 1;
	return 0;
}

int stackcount(struct nodestack* stack) 
{
	int count = 0;
	for (struct nodestackitem * si = stack->first; si; si = si->next)
		count++;
	return count;
}


int findmax(struct nodestack* stack, struct node* node, int comingfrom, int childstrength, int* maxlength, int *maxlengthstrength) {
	int isinstack  = instack(stack, node);

	push(stack, node);
	int sc = stackcount(stack);
	struct node** next = node->one == comingfrom ? node->mesh->twos :node->mesh->ones;
	int maxstrength = 0;

	if (isinstack) {	
		if (*maxlength < sc) {
			*maxlengthstrength = childstrength;
			*maxlength = sc;
		}
		else if (*maxlengthstrength < childstrength && *maxlength == sc)
			*maxlengthstrength = childstrength;
		// Cannot connect, because this element has already been used
		maxstrength = childstrength;
	}
	else {
		// We know we got at least this far.
		maxstrength = childstrength + node->one + node->two;
		if (*maxlength < sc) {
			*maxlengthstrength = maxstrength;
			*maxlength = sc;
		}
		else if (*maxlengthstrength < maxstrength && *maxlength == sc)
			*maxlengthstrength = maxstrength;

		int goingto = node->one == comingfrom ? node->two : node->one;

		//  Run past all the connected nodes on the other side
		for ( ; *next; next++) {
			int strength = findmax(stack, *next, goingto, childstrength + node->one + node->two, maxlength, maxlengthstrength);
			if (strength > maxstrength) {
				maxstrength = strength;
			}
		}
	}
	pop(stack);
	return maxstrength;
}

int main()
{
	char line[100];
	struct nodelist* list = NULL;

	while (fgets(line, sizeof line, stdin) != NULL) {
		char* one = strtok(line , " /\n");
		char* two = strtok(NULL, " /\n");
		struct node *newnode = malloc(sizeof *newnode);
		newnode->one = atoi(one);
		newnode->two = atoi(two);
		newnode->mesh = NULL;
		newnode->beststrong = 0;
		struct nodelist* newnodelist = malloc(sizeof *newnodelist);
		newnodelist->next = list;
		newnodelist->node = newnode;
		list = newnodelist;
	}

	for (struct nodelist* nl = list; nl; nl = nl->next) {
		struct node* node = nl->node;
		node->mesh = malloc(sizeof *node->mesh);

		memset(node->mesh->ones, 0, sizeof node->mesh->ones);
		memset(node->mesh->twos, 0, sizeof node->mesh->twos);
		int onescount = 0;
		int twoscount = 0;
		for (struct nodelist* nl2 = list; nl2; nl2 = nl2->next) {
			if (nl != nl2) {
				if (node->one == nl2->node->one || node->one == nl2->node->two) {
					node->mesh->ones[onescount++] = nl2->node;
				}
				if (node->two == nl2->node->one || node->two == nl2->node->two) {
					node->mesh->twos[twoscount++] = nl2->node;
				}
			}
		}
	}

	struct nodestack stack;
	stack.first = NULL;
	int maxlength = 0;
	int maxlengthstrength = 0;

	for (struct nodelist* nl = list; nl; nl = nl->next)
		if (nl->node->one == 0 || nl->node->two == 0) {	
			int maxstrength = findmax(&stack, nl->node, 0, 0, &maxlength, &maxlengthstrength);
			printf("Maxlength = %d\n", maxstrength);
		}
	printf ("Strength %d of maxlength %d\n", maxlengthstrength, maxlength);
	
		
	return 0;
}
