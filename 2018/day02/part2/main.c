#include <stdio.h>
#include <string.h>
#include <stdlib.h>


int nearmatch(char *s1, char* s2)
{
	int mismatchcount= 0;
	while (*s1 && *s2) 
		if (*(s1++) != *(s2++))
			mismatchcount++;
	return mismatchcount;
}

char* commonchars(char* s1, char* s2)
{
	char* result = malloc(strlen(s1));
	for (char* s3 = result; *s1 && *s2; s1++, s2++)
		if (*s1 == *s2)	 {
			*(s3++) = *s1;
			*s3 = 0;	
		}
	return result;
}


int main()
{
	char line[100];
	char *lines[1000];
	int linecount = 0;

	while (fgets(line, sizeof line, stdin) != NULL) {
		char *s = strtok(line, "\n\t ");
		lines[linecount++] = strdup(s);
	}

	for (int i = 0; i < linecount - 1; i++)
		for (int j = i + 1; j < linecount; j++) {
			if (nearmatch(lines[i], lines[j]) == 1) {
				printf ("%s\n", commonchars(lines[i], lines[j]));
			}
		}
	return 0;
}


