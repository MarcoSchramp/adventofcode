
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<string.h>

int main(int argc, char* argv[])
{
	char line[1024];
	int numbers[1024];
	int numbercount;
	int sum = 0;

	while (fgets(line, sizeof line, stdin) != NULL) {
		numbercount = 0;
		for (char *token = strtok(line, " \t\n");
			token; token = strtok(NULL, " \t\n")) {
			numbers[numbercount++] = atoi(token);
		}
		for (int i = 0; i < numbercount; i++) 
			for (int j = 0; j < numbercount;j++)
				if (numbers[i] % numbers[j] == 0 && i != j) {
					printf ("Match %d / %d = %d\n", numbers[i], numbers[j], numbers[i] / numbers[j]);
					sum += numbers[i] / numbers[j];
				}
	}
	printf("Sum = %d\n", sum);

	return 0;
}
