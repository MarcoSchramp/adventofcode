#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXBUCKETS 100

struct history {
	int buckets[MAXBUCKETS];
	struct history* prev;
} *history = NULL;

int inhistory (int* buckets, int size)
{
	struct history *h = history;
	int count = 0;
	while (h) {
		count++;
		if (memcmp(buckets, h->buckets, size * sizeof *buckets) == 0)
			return count;
		h = h->prev;
	}
	return 0;
}

void addhistory(int* buckets, int size)
{
	struct history* h = malloc(sizeof *h);
	memcpy(h->buckets, buckets, size * sizeof *buckets);
	h->prev = history;
	history = h;
}
	
int main()
{
	int buckets[MAXBUCKETS];
	int lastbucket = 0;
	char line[2000];
	fgets(line, sizeof line, stdin);
	for(char *token = strtok(line, " \t\n"); token; token = strtok(NULL, " \t\n") ) {
		buckets[lastbucket++] = atoi(token);
	}

	int circlefound;
	int step = 0;
	do {
		circlefound = inhistory(buckets, lastbucket);
		if (!circlefound) {
			addhistory(buckets, lastbucket);
			
			int maxpos = 0;
			for (int i = 1; i < lastbucket; i++)
				if (buckets[maxpos] < buckets[i])
					maxpos = i;

			int count = buckets[maxpos];
			buckets[maxpos] = 0;
			for (int i = 1; i <= count; i++)	
				buckets[ (maxpos + i) % lastbucket ]++;
			step++;
		}
	} while(!circlefound);

	printf("Steps = %d, circle = %d\n", step, circlefound);

	return 0;
}

