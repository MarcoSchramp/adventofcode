#include <stdlib.h>
#include <stdio.h>
#include <string.h>


size_t findpatternlength (char* buffer)
{
	size_t len = strlen(buffer);
	if (len == 0) return 0;

	char* patternbuffer = malloc(len * sizeof *patternbuffer); // No need to manage terminating \0
	if (!patternbuffer)  {
		fprintf (stderr, "Out of memory\n");
		exit(EXIT_FAILURE);
	}

	int found = 1;
	// Find possible repeat pattern with repeat length len
	size_t repeat;
	for (repeat = 1;  repeat <= len; repeat++) {
		// Use this buffer to build the fill pattern

		// Assume all free fillable positions to start with
		memset (patternbuffer, '?', repeat);
		found = 1; // Flag to indicate that pattern is OK.

		// for each offset in pattern
		for (size_t offset = 0; found && offset < repeat; offset++) {

			// Walk through the input buffer in repeat steps
			for (size_t step = 0; found && offset + step < len ; step += repeat) {

				// Test if the input has the same character on these position or only wildcards
				if (patternbuffer[offset] == '?')
					// When current pattern has wildcard, copy character form input (may be wild card or actual letter)
					patternbuffer[offset] = buffer[offset + step]; // Fills with color or ?
				else if (buffer[step+offset] != '?' && patternbuffer[offset] != buffer[step+offset]) {
					// The color is determined by previous step (no wildcard in patternbuffer)
					// But the input also has no wildcard.
					// Conflicting character in this repeat pattern--> stop here
					found = 0;
				}
				// Else (character in pattern matches character in input buffer!! --> just continue searching
			}
		}		

		// Stop searching when a matching patternlength is found
		if (found) 
			break;
	}
	free(patternbuffer);
	return repeat;
}

int main(void)
{
	size_t buffersize = 0;
	char *buffer = NULL;
	size_t instructioncount = 0;
	char* longbuffer = strdup("");
	if (!longbuffer) {
		fprintf (stderr, "Out of memory during init\n");
		return EXIT_FAILURE;
	}

	while (getline(&buffer, &buffersize, stdin) != -1) {
		// Terminate strings before carraige return and newlines
		char *nl = strchr(buffer, '\n'); if (nl) *nl = 0;
		char *cr = strchr(buffer, '\r'); if (cr) *cr = 0;
		size_t len = strlen(buffer);
		if (!len) continue; // Skip empty lines
		// Validate expected characters
		if (len != strspn(buffer, "roygbv?")) {
			fprintf(stderr, "Unexpected input\n");
			return EXIT_FAILURE;
		}

		// Reallocate long buffer to hold additional text
		longbuffer = realloc(longbuffer, strlen(longbuffer) + len + 1);
		if (!longbuffer) {
			fprintf (stderr, "Out of memory long buffer\n");
			return EXIT_FAILURE;
		}

		// Catenate into long string
		strcat (longbuffer, buffer);
			
		instructioncount += findpatternlength(buffer);
			
	}
	printf("Total instruction count = %zu\n", instructioncount);

	printf ("Long code %zu\n", findpatternlength(longbuffer));

	free(buffer);
	free(longbuffer);
		
	return EXIT_SUCCESS;
}
