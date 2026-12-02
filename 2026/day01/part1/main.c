#include <stdlib.h>
#include <stdio.h>
#include "listsort.h"

#define TOP 3

struct bucket {
	struct bucket* next;
	int id;
	int count;
};

int bucket_large_to_small_cmp(struct bucket* left, struct bucket* right)
{
	if (left->count > right->count) return 1;
	return 0;
}

int bucket_small_to_large_cmp(struct bucket* left, struct bucket* right)
{
	if (left->count < right->count) return 1;
	return 0;
}

MERGESORT(bucket_large_to_small, struct bucket, bucket_large_to_small_cmp)
MERGESORT(bucket_small_to_large, struct bucket, bucket_small_to_large_cmp)

void upsert(struct bucket** bucketlist, int id)
{
	while (*bucketlist) {
		if ((*bucketlist)->id == id) {
			(*bucketlist)->count++;
			return;
		}
		bucketlist = &(*bucketlist)->next;
	}	
	*bucketlist = malloc( sizeof **bucketlist);
	if (! *bucketlist) {
		perror ("Out of memory");
		exit(EXIT_FAILURE);
	}
	(*bucketlist)->id = id;
	(*bucketlist)->count = 1;
	(*bucketlist)->next = NULL;
}
			

int main()
{
	struct bucket* bucketlist = NULL;
	int v;
	while (scanf("%d", &v) == 1)
		upsert(&bucketlist, v);
	if (!feof(stdin)) {
		fprintf (stderr, "Unexpected input in stream\n");
		return EXIT_FAILURE;
	}

	bucketlist = bucket_large_to_small_sortlist(bucketlist);
	struct bucket *bl = bucketlist;
	int i;
	long product = 1;
	for (i = 0; i < TOP && bl != NULL; i++, bl = bl->next) {
		product *= bl->id;
	}
	if (i != TOP) {
		fprintf(stderr, "Less than 3 items in the list\n");
		return EXIT_FAILURE;
	}
	printf ("Result (part1) = %ld\n", product);


	bucketlist = bucket_small_to_large_sortlist(bucketlist);

	// We know that there'm more than TOP elements in the list so no end-of-list test
	product = 1;
	bl = bucketlist;
	for (i = 0; i < TOP; i++, bl = bl->next) {
		product *= bl->id;
	}
	printf ("Result (part2) = %ld\n", product);

	return EXIT_SUCCESS;
}
