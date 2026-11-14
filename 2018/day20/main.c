#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// Order numbers of direction are such then when adding 2 and modulo, you get
// the opposite direction
#define NORTH 0
#define EAST  1
#define SOUTH 2
#define WEST  3
#define MAX_DIR 4

struct room {
	int x;
	int y;
	struct room* room[MAX_DIR]; // For neighbouring rooms
	int distance;
};

struct roomlist {
	struct room* room;
	struct roomlist* next;
};


// Global roomlist with all rooms
struct roomlist* roomlist;

struct room* getroom(int x, int y)
{
	for (struct roomlist* rl = roomlist; rl; rl = rl->next)
		if (rl->room->x == x && rl->room->y == y)
			return rl->room;
	return NULL;

}

struct room* addroom(int x, int y)
{
	struct room* newroom = malloc (sizeof *newroom);
	newroom->x = x;
	newroom->y = y;
	newroom->room[NORTH] = newroom->room[EAST] = newroom->room[SOUTH] = newroom->room[WEST] =  NULL;
	newroom->distance = -1;
	
	struct roomlist *rl = malloc (sizeof *rl);
	rl->room = newroom;
	rl->next = roomlist;

	roomlist = rl;

	return newroom;
}

struct room* connectroom(struct room* r, int dir)
{
	int x = r->x;
	int y = r->y;
	switch(dir) {
		case NORTH: y--; break;	
		case SOUTH: y++; break;
		case EAST: x++; break;
		case WEST: x--; break;
	}
	struct room* result = getroom(x,y);
	if (!result) {
		result = addroom(x,y);
	}

	// Connect the room-points for doors
	r->room[dir] = result;
	result->room[(dir+2) % MAX_DIR] = r; 
		
	return result;
}

void updateroomlist(struct roomlist* list ,int dir)
{
	for (struct roomlist* l = list; l ; l = l->next) 
		l->room = connectroom(l->room, dir);
}

void collapseroomlist (struct roomlist* root)
{
	// remove duplicates
	for (; root; root = root->next) {
		struct roomlist **next = &root->next;
		struct room* baseroom = root->room;
		while (*next) {
			struct room* nextroom = (*next)->room;
			if (nextroom->x == baseroom->x  && nextroom->y == baseroom->y) {
				struct roomlist *del = *next;
				*next = (*next)->next;
				free(del);
			}
			else 
				next = &(*next)->next;
		}
	}
}

struct roomlist* duproomlist(struct roomlist* roomlist)
{
	struct roomlist* rl = NULL;
	for (; roomlist; roomlist = roomlist->next) {
		struct roomlist* newrl = malloc(sizeof *newrl);
		newrl->next = rl;
		newrl->room = roomlist->room;
		rl = newrl;
	}
	return rl;
}

void append(struct roomlist* base, struct roomlist* appendlist)
{
	struct roomlist** rl = &base->next;
	while (*rl)
		rl  = &(*rl)->next;
	*rl = appendlist;
}

void freeroomlist(struct roomlist *roomlist)
{
	while (roomlist) {
		struct roomlist *del = roomlist;
		roomlist = roomlist->next;
		free(del);
	}
}
void freeroomlistall(struct roomlist *roomlist)
{
	while (roomlist) {
		struct roomlist *del = roomlist;
		roomlist = roomlist->next;
		free(del->room);
		free(del);
	}
}
	
struct roomlist* parseexpression(struct roomlist* currentrooms)
{
	int c;
	// This is output, which starts from the current situation
	struct roomlist* outputroomlist = duproomlist(currentrooms);

	while ( (c = getchar()) != EOF ) {
		switch (c) {
			case 'N': updateroomlist(outputroomlist, NORTH); break;
			case 'E': updateroomlist(outputroomlist, EAST); break;
			case 'S': updateroomlist(outputroomlist, SOUTH); break;
			case 'W': updateroomlist(outputroomlist, WEST); break;
		
			case '|':
				append(outputroomlist, parseexpression(currentrooms));
				collapseroomlist(outputroomlist);
				return outputroomlist; 
			case ')': return outputroomlist;
			case '(':  {
				struct roomlist* newoutputroomlist = parseexpression(outputroomlist); 
				freeroomlist(outputroomlist);
				outputroomlist = newoutputroomlist;
				}
				break;
			case '^': break; // Ignore
			case '$': return outputroomlist;
			case '\n': break; // Ignore
			case '\r': break; // Ignore
			default: fprintf (stderr, "Unexpected character %c in input\n", c); exit(EXIT_FAILURE);
		}
		
	}
	fprintf (stderr, "Unexpected end-of-file\n");
	exit(EXIT_FAILURE);
	return 0;
}

int setdistance(struct room* room, int distance)
{
	if (room && room->distance == -1)  {
		room->distance = distance;
		return 1;
	}
	return 0;
}
	
		
int setdistances()
{
	int distance = 0;
	int found = 0;
	do {
		found = 0;
		for (struct roomlist *rl = roomlist; rl; rl = rl->next) {
			struct room* room = rl->room;
			if (room->distance == distance) {
				found |= setdistance(room->room[NORTH],distance+1);
				found |= setdistance(room->room[EAST],distance+1);
				found |= setdistance(room->room[SOUTH],distance+1);
				found |= setdistance(room->room[WEST],distance+1);	
			}
		}
		if (found)
			distance++;
	} while (found);
	return distance;
}

int countdistances(int max)
{
	int count = 0;
	for (struct roomlist *rl = roomlist; rl; rl = rl->next) 
		if (rl->room->distance >= max)
			count++;
	return count;
}
	
	

int main()
{
	// We need to start, so assume we are in room 0,0
	struct room* first = addroom(0,0);
	first->distance = 0;

	// Add the room to the roomlist that must be processed.
	struct roomlist* rl = malloc (sizeof *rl);
	rl->next = NULL;
	rl->room = first;

	// The function returns a list of end-of-paths
	struct roomlist*out = parseexpression(rl);
	freeroomlist(rl);

	// These can be thrown away, the map is complete
	freeroomlist(out);

	int maxdistance = setdistances();
	printf ("Longest shortest path = %d\n", maxdistance);
	int morethanthousand = countdistances(1000);
	
	printf ("%d rooms are more than 1000 doors away\n", morethanthousand);

	// cleanup the global list of rooms
	freeroomlistall(roomlist);
	
	return 0;
}
	

