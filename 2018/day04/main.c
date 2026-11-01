#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* lines[2000];
int linecount = 0;

struct period {
	struct period* next;
	int from;
	int to;
};

struct day {
	struct day* next;
	struct period* periods;
};

struct guard {
	struct guard* next;
	int id;
	struct day* days;
};

int cmp (const void* a, const void* b) {
	char *ca = *(char**) a;
	char *cb = *(char**) b;
	int result = strcmp(ca, cb);
	return result;
}
int daysinmonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};


struct guard* getguard(struct guard**list , int guardid)
{
	for (struct guard* g = *list; g; g = g->next)
		if (g->id == guardid)
			return g;
	struct guard *g = malloc (sizeof *g);
	g->id = guardid;
	g->days = NULL;
	g->next = *list;
	*list = g;
	return g;
}

struct day* addday(struct guard* guard)
{
	struct day* d = malloc(sizeof *d);
	d->periods = NULL;
	d->next = guard->days;
	guard->days = d;
	return d;
}

struct period* addperiod(struct day* day, int from, int to)
{
	struct period* p = malloc(sizeof *p);
	p->from = from;
	p->to = to;
	p->next = day->periods;
	day->periods = p;
	return p;
}

int main() 
{
	char line[100];

	while (fgets(line, sizeof line, stdin) != NULL)
		lines[linecount++] = strdup(line);

	// Simply sort the lines alphabetically, that also sorts in the timeline...
	qsort (lines, linecount, sizeof lines[0], cmp);

	struct guard* guardlist = NULL;
	int guardid;
	int from;
	struct day* d = NULL;
	

	for (int i = 0; i < linecount; i++) {
		strtok(lines[i], "[]:- #\n"); // skip
		strtok(NULL,     "[]:- #\n"); // skip
		strtok(NULL,     "[]:- #\n"); // skip
		char* hour   = strtok(NULL,     "[]:- #\n");
		char* minute = strtok(NULL,     "[]:- #\n");
		char* word1  = strtok(NULL,     "[]:- #\n");
		char* word2  = strtok(NULL,     "[]:- #\n");
		int minutetime = atoi(minute) + 60*atoi(hour) + 60*24*( atoi(hour) > 12 ? -1 : 0);
		if (strcmp(word1, "Guard") == 0) {
			guardid = atoi(word2);
			struct guard *g = getguard(&guardlist, guardid);
			d = addday(g);
		}
		else if (strcmp(word1, "falls") == 0) {
			from = minutetime;
		}
		else if (strcmp(word1, "wakes") == 0) {
			int to = minutetime;
			addperiod(d, from ,to);
		}
	}


	int maxtotaltime = 0;
	struct guard* totalsleeptimeguard;
	for (struct guard *g = guardlist; g; g = g->next) {
		int totaltime = 0;
		for (struct day* d = g->days; d; d = d->next)
			for (struct period* p = d->periods; p; p = p->next) {	
				totaltime += p->to - p->from;
		}
		if (totaltime > maxtotaltime) {
			maxtotaltime = totaltime;
			totalsleeptimeguard = g;
		}
	}

	int totalsleepcount = 0;
	int totalsleepyminute;
	for (int minute = 0; minute <= 60; minute++) {
		int sc = 0;
		for (struct day* d = totalsleeptimeguard->days; d; d = d->next)
			for (struct period* p = d->periods; p; p = p->next)
				if (p->from <= minute && p->to > minute)
					sc++;

		if (sc > totalsleepcount) {
			totalsleepcount = sc;
			totalsleepyminute = minute;
		}
	}
	printf ("day 1: result =  %d\n", totalsleeptimeguard->id * totalsleepyminute);

	// Let's assume that the first guard in the list is the sleepy guardlist. however, with a sleepcount of none...
	struct guard* sleepyguard = guardlist;
	int sleepcount = 0;
	int sleepyminute;
	for (struct guard *g = guardlist; g; g = g->next)
		for (int minute = 0; minute <= 60; minute++) {
			int sc = 0;
			for (struct day* d = g->days; d; d = d->next)
				for (struct period* p = d->periods; p; p = p->next)
					if (p->from <= minute && p->to > minute)
						sc++;
	
			if (sc > sleepcount) {
				sleepcount = sc;
				sleepyminute = minute;
				sleepyguard = g;
			}
		}
	printf ("Day 2: result =  %d\n", sleepyguard->id * sleepyminute);
	return 0;
}

