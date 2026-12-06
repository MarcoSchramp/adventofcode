#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// These are the operations in my input. Too few to build a
// complete parser, hardcode instead.
long long bpsp (long long input) { return input / 10; }
long long two (long long input) { return input * 10 + 2; }
long long nine (long long input) { return input * 10 + 9; }
long long zerotofour (long long input) {
	char buf[40];
	sprintf (buf, "%lld", input);
	char* c;
	while ((c = strchr(buf, '0')))
		*c = '4';
	return atoll(buf);
}
long long starnine (long long input) { return input * 9; }
long long slashtwo (long long input) { return input / 2; }
long long oct (long long input) {
	char buf[40];
	sprintf (buf, "%llo", input);
	return atoll(buf);
}
long long starsix (long long input) { return input * 6; }
long long onetonine (long long input) {
	char buf[40];
	sprintf (buf, "%lld", input);
	char* c;
	while ((c = strchr(buf, '1')))
		*c = '9';
	return atoll(buf);
}

// All operations in a list
long long (*ops[])(long long)  = {
	bpsp,
	two,
	nine,
	zerotofour,
	starnine,
	slashtwo,
	oct,
	starsix,
	onetonine
};

// And the size of the list
#define OPS_COUNT (sizeof ops / sizeof *ops)


// Collect all outcomes when 3 operations are done 
long long outcomes[OPS_COUNT * OPS_COUNT * OPS_COUNT];

// Use this functions to sort the outcomes 
int outcomes_cmp(const void *left, const void *right) {
	long long l = *(const long long *) left;
	long long r = *(const long long *) right;
	if (l < r) return -1;
	if (l > r) return 1;
	return 0;
}


// Part 2 setup: display has only 4 positions, so all values must be less than VALUE_LIMIT
#define VALUE_LIMIT 10000

// The question is which values can be reached: this table tracks this for VALUE_LIMIT results.
// Initial value: all not reachable
int reached[VALUE_LIMIT];

// Use a queue to process all possible keystrokes
struct queueditem {
	struct queueditem* next;
	long long v;
};
struct queueditem* head = NULL;
struct queueditem* tail = NULL;

void enqueue(long long v)
{
	struct queueditem* qi = malloc (sizeof *qi);
	qi->v = v;
	qi->next = NULL;
	if (tail)
		tail->next = qi;
	else 
		head = qi;
	tail = qi;
}

struct queueditem* dequeue()
{
	if (!head) return NULL;
	struct queueditem* qi = head;
	head = head->next;
	if (!head)
		tail = NULL;
	return qi;
}

int main(void)
{
	// Simply loop over all possible combinations of operations
	for (int i = 0; i < OPS_COUNT * OPS_COUNT * OPS_COUNT; i++)
		outcomes[i] =  ops[i % OPS_COUNT](ops[(i / OPS_COUNT) % OPS_COUNT](ops[i / OPS_COUNT/ OPS_COUNT](0)));

	// sort them incrementaly
	qsort(outcomes, OPS_COUNT * OPS_COUNT * OPS_COUNT, sizeof *outcomes, outcomes_cmp);

	// Sum the unique values
	long long *prev =  NULL;
	long long sum = 0;
	for (int i = 0; i < OPS_COUNT * OPS_COUNT * OPS_COUNT; i++) 
		if (!prev || *prev  != outcomes[i]) {
			sum += outcomes[i];
			prev = &outcomes[i];
		}
	printf ("Sum of all reachable numbers in 3 ops = %lld\n", sum);

	// Part two: queue the initial state (0) and mark this as reachable 
	enqueue (0);
	reached[0] = 1;
	
	// Dequeue value and calculate possible next values. 
	// If the value has not been reached before, enqueue it.
	struct queueditem* qi;
	while ((qi = dequeue())) {
		for (int i = 0; i < OPS_COUNT; i++) {
			long long output = ops[i](qi->v);
			// New rule: when the new values exceeds the value limit, the old value remains (the operation is ignored)
			if (output >= VALUE_LIMIT)
				output = qi->v;

			// No need to search any further when the value has already been reached
			if (!reached[output]) {
				// Not reached --> enqueue research and mark this position as reachable
				enqueue(output);
				reached[output] = 1;
			}
		}
		free(qi);
	}

	// Sum all values that can be reached.
	int sum2 = 0;
	for (int i = 0; i < VALUE_LIMIT; i++)
		if (reached[i]) sum2 += i;

	printf ("Reachable %d\n", sum2);

	return EXIT_SUCCESS;
			
}
