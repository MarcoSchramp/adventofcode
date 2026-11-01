
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXCHILD 100
#define MAXMETA 100

struct node {
	struct node* children[MAXCHILD];
	int metadata[MAXMETA];
	int metadatacount;
	int childcount;
};

struct node* readnode(int level)
{
	int nodecount;
	int metadatacount;
	struct node* result  = malloc(sizeof *result);

	scanf("%d %d", &nodecount, &metadatacount);

	result->childcount = nodecount;
	result->metadatacount = metadatacount;
	if (nodecount > MAXCHILD)
		printf ("Too many children %d\n", nodecount);
	if (metadatacount > MAXMETA)
		printf ("Too many metadata %d\n", metadatacount);

	for (int i = 0; i < nodecount; i++) {
		result->children[i] = readnode(level+1);
	}
	for (int i = 0; i < metadatacount; i++) {
		scanf("%d", &result->metadata[i] );
	}
	return result;
}


int summetadata(struct node* node)
{
	int sum = 0;
	for (int i = 0; i < node->metadatacount; i++)
		sum += node->metadata[i];
	for (int i = 0; i < node->childcount; i++)
		sum += summetadata(node->children[i]);
	return sum;
}

int summetadata2(struct node* node)
{
	int sum = 0;
	if (node->childcount > 0) {
		for (int i = 0; i < node->metadatacount; i++) {
			int nodeid = node->metadata[i] - 1;
			if (nodeid >= 0 && nodeid < node->childcount)
				sum += summetadata2(node->children[nodeid]);
		}
	}
	else {
		for (int i = 0; i < node->metadatacount; i++)
			sum += node->metadata[i];
	}
	return sum;
}

int main() {
	struct node* node = readnode(0);

	printf("%d\n", summetadata(node));
	printf("%d\n", summetadata2(node));
	return 0;
}
	
