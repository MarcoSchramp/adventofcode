
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<string.h>

int main(int argc, char* argv[])
{
	char line[1024];
	int sum = 0;

	while (fgets(line, sizeof line, stdin) != NULL) {
		int linemin = INT_MAX;
		int linemax = INT_MIN;
		for (char *token = strtok(line, " \t\n");
			token; token = strtok(NULL, " \t\n")) {
			int v = atoi(token);
			printf ("v = %d from %s\n", v, token);
			if (linemin > v) linemin = v;
			if (linemax < v) linemax = v;
		}
		sum += linemax - linemin;
	}
	printf("Sum = %d\n", sum);

	return 0;
}
