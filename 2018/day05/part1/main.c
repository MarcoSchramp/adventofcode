#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define LENGTH 60000
char buffer[LENGTH];
char redux[LENGTH];

int main()
{
	fgets(buffer, sizeof buffer, stdin);

	for (char *c = buffer; *c; c++)
		if (*c == '\n') *c = 0;

	int found = 0;
	do {
		found = 0;
		for (char alpha = 0; alpha  < 26; alpha++) {
			char *in = buffer;
			char *out = redux;
			char c1 = 'a' + alpha;
			char c2 = 'A' + alpha;
			for (; *in; in++) {
				if (*in == c1 && *(in+1) == c2) {
					in++; // skip this letter and also next
					found = 1;
				}
				else if (*in == c2 && *(in+1) == c1) {
					in++; // skip this letter and also next
					found = 1;
				}
				else
					*(out++) = *in;
			}
			*out = 0;
			strcpy(buffer, redux);
		}
		// add terminating zero!
	}
	while (found);
	printf ("Unit = %lu\n", strlen(buffer));
	return 0;
}
