#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 200000

int main()
{
	char* sieve = malloc(SIZE);

	memset(sieve, 0, SIZE);

	for (int i = 2 ; i < SIZE; i++) {
		if (!sieve[i]) {
			for (int j = i+i; j < SIZE; j += i)
				sieve[j] = 1;
		}

	}

	for (int i = 106700; i <= 123700 ;  i+= 17)
		if (sieve[i])
			printf("%d\n", i);
	
	return 0;
}
