#include<stdlib.h>
#include<stdio.h>
#include<string.h>

#define MAXPWD 100

int main(int argc, char* argv[])
{
	char line[1000];
	char *pwd[MAXPWD];
	int validcount = 0;

	while(fgets(line, sizeof line, stdin) != NULL) {
		memset(pwd, 0, sizeof pwd);
		int pwdindex = 0;
		for (char *token =strtok(line, " \t\n"); token; token = strtok(NULL, " \t\n")) {
			pwd[pwdindex++] = strdup(token);
		}
		int valid = 1;
		for (int i = 0; i < pwdindex -1; i++)
			for(int j = i + 1; j < pwdindex; j++)
				valid &= strcmp(pwd[i], pwd[j]) != 0;
		if (valid) validcount++;
		for (int i = 0; i < MAXPWD; i++)
			if (pwd[i]) free(pwd[i]);
	}
	printf ("Valid passphases = %d\n", validcount);
	return 0;
}
		
