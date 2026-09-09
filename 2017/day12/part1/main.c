#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_NEIGHBOURS 100

struct node {
	struct node* next;
	int nodeid;
	int tainted;
	struct node* neighbours[MAX_NEIGHBOURS];
};

struct node * nodelist = NULL;

struct node* findnode(int id)
{
	for (struct node* node = nodelist; node; node=node->next)
		if (node->nodeid == id)
			return node;

	// Does not exist --> create
	struct node* newnode = malloc(sizeof *newnode);
	newnode->next = nodelist;	
	nodelist = newnode;
	newnode->nodeid = id;
	newnode->tainted = 0;
	memset(newnode->neighbours, 0, sizeof newnode->neighbours);

	return newnode;
}

void add_neighbour(struct node* node, struct node* neighbour)
{
	int i = 0;
	for(; node->neighbours[i]; i++) 
		if (node->neighbours[i] == neighbour)
			return;
	node->neighbours[i] = neighbour;
}

int countandtaint(struct node* node)
{
	if (node->tainted) return 0;
	int count = 1;
	node->tainted = 1;
	for(int i = 0; node->neighbours[i]; i++)
		count += countandtaint(node->neighbours[i]);
	return count;
}

int main(int argc, char* argv[])
{
	char line[2000];

	while (fgets(line, sizeof line, stdin) != NULL) {
		char separator[] = " ,<->\n";

		char *from = strtok(line, separator);
		int fromid = atoi(from);
		struct node* fromnode = findnode(fromid);

		for(char *to = strtok(NULL, separator); to ; to = strtok(NULL, separator)) {
			int toid = atoi(to);
			struct node* tonode = findnode(toid);
			add_neighbour(fromnode, tonode);
			add_neighbour(tonode, fromnode);
		}
	}

	struct node* nullnode = findnode(0);
	int count = countandtaint(nullnode);
	int groupcount = 1;
	for(struct node* node = nodelist; node; node = node->next) {
		if (!node->tainted) {
			groupcount++;
			countandtaint(node);
		}
	}
	printf ("0 has %d nodes in the connection group\n", count);
	printf ("There are %d groups\n", groupcount);
	return 0;
}
	
