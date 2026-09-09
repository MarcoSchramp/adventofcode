
#include<stdlib.h>
#include <stdio.h>

struct elf {
	struct elf* next;
	int elfno;
	int packagecount;
};

struct elf *currentelf = NULL;

#define ELFCOUNT 3005290
//#define ELFCOUNT 5

int main(int argc, char* argv[])
{
	struct elf* lastelf = NULL;

	// setup game
	for (int i = ELFCOUNT ; i > 0 ; i--) {
		struct elf* newelf = malloc(sizeof *newelf);
		if (!lastelf) lastelf = newelf;
		newelf -> elfno = i;
		newelf -> packagecount = 1;
		newelf -> next = currentelf;
		currentelf = newelf;
	}
	lastelf -> next = currentelf; // complete circel;

	// play game 
	while (currentelf != currentelf -> next) {
		struct elf* nextelf = currentelf -> next;
//		printf ("%d elf takes presents from %d\n", currentelf->elfno, nextelf->elfno);

		currentelf -> packagecount += nextelf->packagecount;
		currentelf -> next = nextelf -> next;
		free(nextelf);
		currentelf = currentelf -> next;
	}
	printf ("Remaining elf = %d\n", currentelf -> elfno);
		

	return 0;
}
