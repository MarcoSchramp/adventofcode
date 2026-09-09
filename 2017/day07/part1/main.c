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

struct node* get_child_node(node* parent, int index)
{
	struct nodelist * nl = nodelist;
	while (nl) {
		if (node->parent == parent) {
			if (index == 0) return node;
			index--;
		}
		nl = nl->prev;
	}
	return 0;
}

int calculatetotal(struct node *node)
{
	int index  =0;
	int subtotal = 0;
	for (struct node = get_child_node(node, index); node; node = get_child_node(node, ++index)) 
		subtotal += calculatetotal(childnode);
	node->totalweight = subtotal + node->weight;
	return node->totalweight;
}

void findimbalance(struct node* node)
{
	int index  =0;
	int total = -1;
	for (struct node = get_child_node(node, index); node; node = get_child_node(node, ++index))  {
		if (total < 0)
			total 
		subtotal += calculatetotal(childnode);
	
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

	printf ("Root node = %s\n", node->name);
	calculatetotal(node);
	return 0;
}

