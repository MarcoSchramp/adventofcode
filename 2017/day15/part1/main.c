#include <stdlib.h>
#include <stdio.h>


struct generator {
	long currentvalue;
	long factor;
};

#define MODULO 2147483647
#define FACTORA 16807
#define FACTORB 48271
#define SIXTEENBITS 0xFFFF
#define MAXITER 40000000


void next(struct generator* generator)
{
	generator->currentvalue = (generator->currentvalue * generator->factor) % MODULO;
}

int main(int argc, char* argv[])
{
	struct generator generatora;
	struct generator generatorb;
	generatora.factor = FACTORA;
	generatorb.factor = FACTORB;

	char line[100];
	fgets(line, sizeof line, stdin);
	generatora.currentvalue = atol(line);
	fgets(line, sizeof line, stdin);
	generatorb.currentvalue = atol(line);

	long match = 0;
	for (int i = 0; i < MAXITER; i++) {
		next(&generatora);
		next(&generatorb);
		if ((generatora.currentvalue & SIXTEENBITS) == (generatorb.currentvalue & SIXTEENBITS))
			match++;
	}
	printf ("Number of matches: %ld\n", match);

	
	return 0;
}

