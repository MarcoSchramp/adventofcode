
#include <stdio.h>
#include <string.h>

int main()
{
	int letters[26];
	char line[100];

	int twocount = 0;
	int threecount = 0;

	while (fgets(line, sizeof line, stdin) != NULL) {
		// clear letter counters
		memset (letters, 0, sizeof letters);
		char *c = line;
		while (*c && *c >= 'a' && *c <= 'z') 
			letters[*(c++) - 'a']++;
		for (int i = 0 ; i < 26; i++) {
			if (letters[i] == 2) {
				twocount++;
				break;
			}
		}
		for (int i = 0 ; i < 26; i++) {
			if (letters[i] == 3) {
				threecount++;
				break;
			}
		}
	}
	printf("Checksum = %d\n", twocount * threecount);
	return 0;
}
		
