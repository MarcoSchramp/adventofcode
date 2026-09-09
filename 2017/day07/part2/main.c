#include<stdlib.h>
#include<stdio.h>
#include<string.h>

#define NODE_NAME_MAX 20

struct node {
	char name[NODE_NAME_MAX];
	int weight;
	int totalweight;
	struct node* parent;
};

struct nodelist {
	struct node* node;
	struct nodelist* prev;
} *nodelist = NULL;

struct node* get_node(char *name)
{
	struct nodelist * nl = nodelist;
	while (nl) {
		if (strcmp(nl->node->name, name) == 0)
			return nl->node;
		nl = nl->prev;
	}

	// Not found, create entry
	nl = malloc(sizeof *nl);
	nl->node = malloc(sizeof *nl->node);
	nl->prev= nodelist;

	strcpy(nl->node->name , name);
	nl->node->weight = -1;
	nl->node->parent = NULL;

	// Append to list
	nodelist= nl;
	return nl->node;
}

struct node* get_child_node(struct node* parent, int index)
{
	struct nodelist * nl = nodelist;
	while (nl) {
		if (nl->node->parent == parent) {
			if (index-- == 0) return nl->node;
		}
		nl = nl->prev;
	}
	return NULL;
}

int calculatetotal(struct node *node)
{
	int index  =0;
	int subtotal = 0;
	for (struct node* childnode = get_child_node(node, index); childnode; childnode = get_child_node(node, ++index)) 
		subtotal += calculatetotal(childnode);
	node->totalweight = subtotal + node->weight;
	return node->totalweight;
}

int cmp(const void* l, const void* r)
{
	struct node** left = (struct node**) l;
	struct node** right = (struct node**) r;
	return (*left)->totalweight - (*right)->totalweight;
}

void findimbalance(struct node* node)
{
	struct node* children[200];
	int childcount = 0;

	// put them in an array , assume no more than 200 children on a parent
	while ((children[childcount] = get_child_node(node, childcount)) != NULL)
		childcount++;
	if (childcount > 0) {
		qsort(children, childcount, sizeof *children, cmp);

		// After sorting, the offnode must be either first or last in the array
		struct node* offnode = children[0];
		struct node* checknode = children[1];
		if (offnode->totalweight == checknode->totalweight) {
			offnode = children[childcount - 1];

		}

		if (offnode->totalweight != checknode->totalweight) {
			// Report off node
			printf ("Found weight %d(%s) , total weight must be %d(%s) --> node weight(corrected) %d\n", offnode->totalweight, offnode->name, checknode->totalweight , checknode->name, offnode->weight + (checknode->totalweight - offnode->totalweight));
		}
	}
	// And recurse down the tree
	for (int i = 0; i < childcount; i++)
		findimbalance(children[i]);
	
}

void printtree(struct node* node, int level)
{
	printf ("%-*.*s%-8.8s %d / %d\n", level + 5, level + 5, "", node->name, node->weight, node->totalweight);
	int i = 0;
	struct node* child = NULL;
	while ((child = get_child_node(node, i++)) != NULL)
		printtree(child, level + 2);
}

int main()
{
	char line[2000];

	while (fgets(line, sizeof line, stdin) != NULL) {
		// Get name and number
		char *name = strtok(line, " ,()->\n\t"); 
		char *number = strtok(NULL, " ,()->\n\t");
		struct node* parent = get_node(name);
		parent->weight = atoi(number);

		// get remaining names of children
		for (char *token = strtok(NULL, " ,()->\n\t"); token; token = strtok(NULL, " ,()->\n\t")) {
			
			struct node* child = get_node(token);
			child->parent = parent;
		}
	}

	struct node* node = nodelist->node;
	while (node->parent) node = node->parent;

	//printf ("Root node = %s\n", node->name);
	calculatetotal(node);
	printtree(node, 0);
	findimbalance(node);
	return 0;
}

