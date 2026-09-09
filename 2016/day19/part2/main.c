
#include<stdlib.h>
#include <stdio.h>
#include <string.h>


#define ELFCOUNT 3005290
//#define ELFCOUNT 5

int findnext(int* elfcircle, int index) {
	do {
		index = (index + 1) % ELFCOUNT;
	}
	while (!elfcircle[index]);
	return index;
}
int findprev(int* elfcircle, int index) {
	do {
		index = (index - 1 + ELFCOUNT) % ELFCOUNT;
	}
	while (!elfcircle[index]);
	return index;
}


int main(int argc, char* argv[])
{
	int *elfcircle = NULL;
	elfcircle = malloc(ELFCOUNT * sizeof *elfcircle);
	for (int i = 0; i < ELFCOUNT; i++)
		elfcircle[i] = i + 1;
	int groupsize = ELFCOUNT;

	int currentelf = 0;
	int oppositeelf = ELFCOUNT /2;

	while (currentelf != oppositeelf) {
		// Clear elf who's packages have been picked.
		elfcircle[oppositeelf] = 0;

		// Find new opposite of current
		if (groupsize-- %2) 
			oppositeelf = findnext(elfcircle, oppositeelf);
		else 
			oppositeelf = findprev(elfcircle, oppositeelf);
		
		// Move to next
		currentelf = findnext(elfcircle, currentelf);
		oppositeelf = findnext(elfcircle, oppositeelf);
	}

	printf ("Remaining elf = %d\n", elfcircle[currentelf]);
		

	return 0;
}
