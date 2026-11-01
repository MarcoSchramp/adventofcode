#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define LENGTH 60000
char orig[LENGTH];
char buffer[LENGTH];
char redux[LENGTH];

int main()
{
	fgets(orig, sizeof orig, stdin);

	for (char *c = orig; *c; c++)
		if (*c == '\n') *c = 0;


	int shortest = strlen(orig) + 1;
	for (int remalpha = 0; remalpha < 26; remalpha++) {
		int found = 0;
		char remc1 = 'a' + remalpha;
		char remc2 = 'A' + remalpha;
	
		strcpy(buffer, orig);

		// First remove the specific unit from the polymer
		char *in = buffer;
		char *out = redux;
		for (; *in; in++) 
			if (*in != remc1 && *in != remc2)
				*(out++) = *in;
		*out = 0;

		strcpy (buffer, redux);
		
		// From here normal react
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
		} while (found);
		int len = strlen(buffer);
		if (shortest > len) shortest = len;
	}	
	printf ("Shortest = %d\n", shortest);
	return 0;
}
