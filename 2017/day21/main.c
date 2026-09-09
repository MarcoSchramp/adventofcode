#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct pattern {
	int size;
	char p[4][4];
};

struct matchlist {
	struct matchlist* next;
	struct pattern in;
	struct pattern out;
};

struct matchlist* list =  NULL;

struct board {
	int size;
	char **pattern;
};

struct pattern rotatepattern(struct pattern in)
{
	struct pattern result;
	if (in.size == 2) {
		result.size = 2;
		result.p[0][0] = in.p[0][1];
		result.p[0][1] = in.p[1][1];
		result.p[1][1] = in.p[1][0];
		result.p[1][0] = in.p[0][0];
	}
	else {
		result.size = 3;
		result.p[0][0] = in.p[0][2];
		result.p[0][2] = in.p[2][2];
		result.p[2][2] = in.p[2][0];
		result.p[2][0] = in.p[0][0];

		result.p[0][1] = in.p[1][2];
		result.p[1][2] = in.p[2][1];
		result.p[2][1] = in.p[1][0];
		result.p[1][0] = in.p[0][1];

		result.p[1][1] = in.p[1][1];
	}
	return result;
}

struct pattern flippattern(struct pattern in)
{
	struct pattern result;
	if (in.size == 2) {
		result.size = 2;
		result.p[0][0] = in.p[1][0];
		result.p[0][1] = in.p[1][1];
		result.p[1][0] = in.p[0][0];
		result.p[1][1] = in.p[0][1];
		
	}
	else {
		result.size = 3;
		result.p[0][0] = in.p[2][0];
		result.p[0][1] = in.p[2][1];
		result.p[0][2] = in.p[2][2];

		result.p[1][0] = in.p[1][0];
		result.p[1][1] = in.p[1][1];
		result.p[1][2] = in.p[1][2];

		result.p[2][0] = in.p[0][0];
		result.p[2][1] = in.p[0][1];
		result.p[2][2] = in.p[0][2];
	}
	return result;
}

int match(struct pattern* p1, struct pattern* p2)
{
	if (p1->size != p2->size) return 0;
	if (p1->p[0][0] != p2->p[0][0]) return 0;
	if (p1->p[0][1] != p2->p[0][1]) return 0;
	if (p1->p[1][0] != p2->p[1][0]) return 0;
	if (p1->p[1][1] != p2->p[1][1]) return 0;
	if (p1 -> size == 3) {
		if (p1->p[0][2] != p2->p[0][2]) return 0;
		if (p1->p[1][2] != p2->p[1][2]) return 0;
		if (p1->p[2][2] != p2->p[2][2]) return 0;
		if (p1->p[2][1] != p2->p[2][1]) return 0;
		if (p1->p[2][0] != p2->p[2][0]) return 0;
	}
	return 1;
}

struct pattern* findmatchingpattern1(struct pattern pin)
{
	for (struct matchlist* ml = list; ml; ml = ml->next) {
		if (match(&pin, &ml->in))
			return &ml->out;
	}
	return NULL;
}
struct pattern* findmatchingpattern(struct pattern pin)
{
	struct pattern* found;
	found = findmatchingpattern1(pin); if (found) return found;
	pin = rotatepattern(pin);
	found = findmatchingpattern1(pin); if (found) return found;
	pin = rotatepattern(pin);
	found = findmatchingpattern1(pin); if (found) return found;
	pin = rotatepattern(pin);
	found = findmatchingpattern1(pin); if (found) return found;
	pin = rotatepattern(pin);
	pin = flippattern(pin);
	
	found = findmatchingpattern1(pin); if (found) return found;
	pin = rotatepattern(pin);
	found = findmatchingpattern1(pin); if (found) return found;
	pin = rotatepattern(pin);
	found = findmatchingpattern1(pin); if (found) return found;
	pin = rotatepattern(pin);
	found = findmatchingpattern1(pin); if (found) return found;
	return NULL;
}
	

struct pattern boardtopattern(struct board* b, int x, int y, int size)
{
	struct pattern result;
	result.size = size;
	for (int i = 0 ; i < size; i++)
		for (int j = 0; j < size; j++)
			result.p[i][j] = b->pattern[x+i][y+j];
	return result;
}

void patterntoboard(struct board* b, struct pattern* p, int x, int y)
{
	for (int i = 0 ; i < p->size; i++)
		for (int j = 0; j < p->size; j++)
			b->pattern[x+i][y+j] = p->p[i][j];
}

struct board* newboard(int size)
{
	struct board* new = malloc(sizeof *new);
	new->pattern = malloc(size * sizeof *new->pattern);
	for (int i = 0; i < size; i++)
		new->pattern[i] = malloc(size * sizeof **new->pattern);
	new->size = size;
	return new;
}

void printboard(struct board *b)
{
	int cellcount = 0;
	printf ("Size = %d\n", b->size);
	for (int y = 0; y < b->size ; y++) {
		for (int x = 0; x < b->size; x++) {
			fputc(b->pattern[x][y], stdout); 
			if (b->pattern[x][y] == '#') cellcount++;
		}
		fputc('\n', stdout);
	}
	printf ("Cell count = %d\n", cellcount);
}

void freeboard(struct board* b)
{
	for (int i = 0; i < b->size; i++)
		free(b->pattern[i]);
	free(b->pattern);
	free(b);
}

int main(int argc, char* argv[])
{
	char line[1000];

	while (fgets(line, sizeof line, stdin) != NULL) {
		struct matchlist* p = malloc(sizeof *p);
		p->next = list;
		list = p;
		char* left = strtok(line, " =>\n");
		char* right = strtok(NULL, " =>\n");

		int i = 0;
		for (char* in = strtok(left, "/"); in; in = strtok(NULL, "/"), i++) {
			for (char *c = in; *c; c++)
				p->in.p[i][c-in]= *c;
			p->in.size = strlen(in);
		}
		i = 0;
		for (char* out = strtok(right, "/"); out; out = strtok(NULL, "/"), i++) {
			for (char *c = out; *c; c++)
				p->out.p[i][c-out]= *c;
			p->out.size = strlen(out);
		}
		i = 0;
	}

	struct board * b = newboard(3);
	b->pattern[0][0] = '.';
	b->pattern[0][1] = '#';
	b->pattern[0][2] = '.';

	b->pattern[1][0] = '.';
	b->pattern[1][1] = '.';
	b->pattern[1][2] = '#';

	b->pattern[2][0] = '#';
	b->pattern[2][1] = '#';
	b->pattern[2][2] = '#';

	printboard(b);

	for (int i = 0;  i < 18 ; i++) {
		struct board* nb;
		if (b->size % 2 == 0) {
			nb = newboard(b->size /2 * 3);
			for (int x = 0 ; x < b->size /2 ; x++) {
				for(int y = 0; y < b->size / 2; y++) {
					struct pattern in = boardtopattern(b, x* 2, y*2, 2);
					struct pattern* out = findmatchingpattern(in);
					patterntoboard(nb, out, x*3, y*3);
				}
			}
		}
		else {
			nb = newboard(b->size /3 * 4);
			for (int x = 0 ; x < b->size /3 ; x++) {
				for(int y = 0; y < b->size / 3; y++) {
					struct pattern in = boardtopattern(b, x* 3, y*3, 3);
					struct pattern* out = findmatchingpattern(in);
					patterntoboard(nb, out, x*4, y*4);
				}
			}
		}
		freeboard(b);
		b = nb;
		printboard(b);
	}	
	freeboard(b);

	return 0;
}
