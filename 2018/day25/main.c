
#include <stdio.h>
#include <stdlib.h>

struct star {
	struct star* next;
	int d1, d2, d3, d4; 
	int constellationid;
	struct connection* connectionlist;
};

struct connection {
	struct star* star;
	struct connection* next;
};

struct star* starlist = NULL;

#define abs(x) ((x) > 0 ? (x) : -(x))

void readstarlist()
{
	int d1, d2, d3, d4;
	while (scanf ("%d,%d,%d,%d\n", &d1, &d2, &d3, &d4) == 4) {
		struct star* new = malloc(sizeof *new);
		new->d1 = d1;
		new->d2= d2;
		new->d3 = d3;
		new->d4 = d4;
		new->constellationid = 0;
		new->connectionlist = NULL;
		new->next = starlist;
		starlist = new;
	}
}

void connectstars()
{
	for (struct star* s1 = starlist; s1; s1=s1->next)
		for (struct star* s2 = starlist; s2; s2=s2->next) {
			if (s1 == s2) continue;

			int distance = abs(s1->d1 - s2->d1);
			distance += abs(s1->d2 - s2->d2);
			distance += abs(s1->d3 - s2->d3);
			distance += abs(s1->d4 - s2->d4);
			if (distance <= 3){
				struct connection* new = malloc(sizeof *new);
				new->star = s2;
				new->next = s1->connectionlist;
				s1->connectionlist = new;
			}
			
		}
}

void sweepstars(struct star* s, int constellationid)
{
	if (s->constellationid != 0) return;
	s->constellationid = constellationid;
	for (struct connection* c = s->connectionlist; c; c = c->next)
		sweepstars(c->star, constellationid);
}

int main() {
	readstarlist();
	connectstars();
	int constellationid = 0;
	for (struct star* s = starlist; s; s=s->next) {
		if (s->constellationid == 0)
			sweepstars(s, ++constellationid);
	}
	printf ("Constellations found = %d\n", constellationid);
	return 0;
}
