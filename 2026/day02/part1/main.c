#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define COLOURS 6
const char pattern[COLOURS + 1] = "roygbv"; // Allow for trailing \0
const char order[COLOURS + 1] = "rvbgyo"; // User for re-ordering commands, allow for terminating 0
long long counters[COLOURS]; // Initialized with zero!

int main()
{
	long long pos = 0; // The first r
	int c;
	while ((c = getchar()) != EOF) {
		if (isspace(c)) continue; // Skip spaces and newlines etc..
		if (c == 0 || !strchr(pattern, c)) {
			fprintf (stderr, "Unexpected input (suck in it)\n");
			return EXIT_FAILURE;
		}
		pos++;
		while (pattern[pos % COLOURS] != c) {
			pos++;
		}
		counters[pos % COLOURS]++;
	}
	printf("Pos (part 1) = %lld\n", pos);

	// The maximum distance is achieved when it repeats the same color for as many steps and 
	// then go to the previous color in the pattern (longest distance between two colors)
	// Note that not all colors may be in the instructions. 
	pos = 0;
	for (int i = 0; i < COLOURS; i++) {
		char c = order[i];
		int counteroffset = strchr(pattern, c) - pattern;
		if (counters[counteroffset] > 0) {
			// First move to the first occurence of c
			pos++;
			while (pattern[pos % COLOURS] != c) {
				pos++;
			}

			// Now just take multiples of rounds moving to the same color
			// Much faster than all the looping
			pos += (counters[counteroffset] - 1)  * COLOURS;
		}
	}

	printf("Pos (part 2) = %lld\n", pos);
	
	return EXIT_SUCCESS;
}

	
		
