#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXLINES 400

struct cart {
	int x;
	int y;
	int dirx;
	int diry;
	int round;
	int removed;
};

char *map[MAXLINES];
int mapheight = 0;

#define MAXCARTS 100

struct cart carts[MAXCARTS];
int maxcarts = 0;

int cmpcart(const void* left, const void* right)
{
	const struct cart* c1 = left;
	const struct cart* c2 = right;
	if (c1->y != c2->y)
		return c1->y - c2->y;
	return c1->x - c2->x;
}



void addcart(int x, int y, int dirx, int diry)
{
	if (maxcarts == MAXCARTS) {
		fprintf(stderr, "Too many carts\n");
		exit(-1);
	}
	printf ("New cart at %d, %d\n", x, y);

	carts[maxcarts].x = x;
	carts[maxcarts].y = y;
	carts[maxcarts].dirx = dirx;
	carts[maxcarts].diry = diry;
	carts[maxcarts].round = 0;
	carts[maxcarts].removed = 0;
	maxcarts++;
}

void step(struct cart* cart)
{
	cart->x += cart->dirx;
	cart->y += cart->diry;

	int newdirx = 0;
	int newdiry = 0;
	switch (map[cart->y][cart->x]) {
		case '/':
			if (cart->dirx == 0) {
				cart->dirx = -cart->diry;
				cart->diry = 0;
			}
			else { // diry == 0!
				cart->diry = -cart->dirx;
				cart->dirx = 0;
			}
			break;
		case '\\':
			if (cart->dirx == 0) {
				cart->dirx = cart->diry;
				cart->diry = 0;
			}
			else { // diry == 0!
				cart->diry = cart->dirx;
				cart->dirx = 0;
			}
			break;
		case '+': 
			// The logic here is based on rotation matrix calculation
			switch(cart->round) {
				case 2: // turn right;
					// (1 0) --> (0 1) --> (-1 0) --> ( 0 -1) --> (0 0 )
					newdirx = -cart->diry;
					newdiry = cart->dirx;
					break;
				case 1: // straight ahead
					newdirx = cart->dirx;
					newdiry = cart->diry;
					break;
				case 0: // turn left;
					// (1 0) <-- (0 1) <-- (-1 0) <-- ( 0 -1) <-- (0 0 )
					newdirx = cart->diry;
					newdiry = -cart->dirx;
					break;
			}
			cart->dirx = newdirx;
			cart->diry = newdiry;

			cart->round = (cart->round + 1) % 3;
			break;
		default:
			break;
	}
}

struct cart* collision(struct cart* cart)
{
	for (int i = 0;  i < maxcarts; i++)
		if (carts+i != cart && !carts[i].removed && carts[i].x == cart->x && carts[i].y == cart->y)
			return carts+i;
	return NULL;
}

void removecart(struct cart * cart) // return listsize after remove
{
	cart->removed = 1;
}

int countcarts() // return listsize 
{
	int listsize = 0;
	for (int i = 0;  i < maxcarts; i++)
		if (!carts[i].removed)
			listsize++;
	return listsize;
}

int main()
{
	char line[400];
	while (fgets(line, sizeof line, stdin) != NULL) {
		if (mapheight == MAXLINES) {
			printf ("Map to large\n");
			exit(-1);
		}
		map[mapheight++] = strdup(line);
	}


	for (int line = 0; line < mapheight; line++) {
		for (char *c = map[line]; *c; c++)  {
			switch (*c) {
				case '^': addcart(c - map[line], line,  0, -1); *c = '|'; break;
				case 'V': 
				case 'v': addcart(c - map[line], line,  0,  1); *c = '|'; break;
				case '<': addcart(c - map[line], line, -1,  0); *c = '-'; break;
				case '>': addcart(c - map[line], line,  1,  0); *c = '-'; break;
				default: ; // ignore
			}
		}
	}

	struct cart* collisioncart = NULL;

	int remaining = countcarts();

	while(remaining > 1) {
		qsort(carts, maxcarts, sizeof carts[1], cmpcart);
		for (int i = 0;  i < maxcarts; i++) {
			if (!carts[i].removed) {
				step(carts+i);
				collisioncart = collision(carts+i);
				if (collisioncart) {
					printf ("Crash at %d,%d\n", carts[i].x , carts[i].y);
					removecart(carts+i);
					removecart(collisioncart);
					remaining = countcarts();
				}
			}
		}
	}

	for (int i = 0;  i < maxcarts; i++) {
		if (!carts[i].removed) {
			printf ("Remaining car at %d,%d\n", carts[i].x, carts[i].y);
		}
	}
	
	return 0;
}
