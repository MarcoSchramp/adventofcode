#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

#define MAXSIZE 500

char grid[MAXSIZE][MAXSIZE];
int maxwidth;
int maxheight;

int main()
{
        int c;
        int x = 0;
        int y = 0;

        while ((c = getchar()) != EOF) {
		// ignore \r from windows platform systems
		// This will not work on
                if (c == '\r') continue;
                else if (c == '\n') {

			//  maxwidth is set when y == 0, so the first line determines maxwidth and this is automatically true
			// every line following line must have same length
			if (x != maxwidth) {
				fprintf (stderr, "Ragged input or empty line: not a rectangular area\n");
				return EXIT_FAILURE;
			}
                        // Start reading new line
                        x = 0;
                        y++;
                }
                else if (c == '.' || c == '#') {
                        if (x == MAXSIZE || y == MAXSIZE) {
				fprintf (stderr, "Unexpected input\n");
				return EXIT_FAILURE;
			}

                        grid[x++][y] = c;

			// Only set maxwidth while analyzing the first line
			if (!y && x > maxwidth) maxwidth = x;
                }
                else {
			fprintf (stderr, "Unexpected input\n");
			return EXIT_FAILURE;
		}
        }
	// Check for raggedness in case the last line doesn't have \n or \r at the end
	// x must be either 0 (start of line) or equal to maxwidth, otherwise it's an error
	if (x && x != maxwidth) {
		fprintf (stderr, "Ragged input, not a rectangular area\n");
		return EXIT_FAILURE;
	}

	if (!x && !y) {
		fprintf (stderr, "Empty grid\n");
		return EXIT_FAILURE;
	}

        maxheight = y + (x != 0); // Add one extra when the last line didn't contain a \n

        int maxsquaresize = (maxwidth < maxheight ? maxwidth : maxheight);
        uint64_t squarecount = 0;
        uint64_t rotsquarecount = 0;
        for (int squaresize = 1; squaresize < maxsquaresize; squaresize++)
                for (x = 0; x < maxwidth - squaresize; x++)
                        for (y = 0; y < maxheight - squaresize; y++) {
                                squarecount += grid[x      ][y             ] == '#' &&
                                        grid[x + squaresize][y             ] == '#' &&
                                        grid[x]             [y + squaresize] == '#' &&
                                        grid[x + squaresize][y + squaresize] == '#';

				for (int rot = 0; rot < squaresize; rot++) 
	                                rotsquarecount += grid[x       + rot][y                   ] == '#' &&
	                                        grid[x + squaresize      ][y              + rot] == '#' &&
	                                        grid[x                   ][y + squaresize - rot] == '#' &&
	                                        grid[x + squaresize - rot][y + squaresize      ] == '#';
			}

        printf ("Number of squares (part 1) = %" PRIu64 "\n", squarecount);           
        printf ("Number of squares (part 2) = %" PRIu64 "\n", rotsquarecount);           

        return EXIT_SUCCESS;                                                          
}

