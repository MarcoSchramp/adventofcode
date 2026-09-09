
#include <stdio.h>

int main(int argc, char* argv[])
{
	int firstchar = EOF;
	int prevchar = EOF;
	int c = EOF;
	int sum=0;
	while ((c = fgetc(stdin)) != '\n') {
		if (firstchar == EOF)
			firstchar = c;
		if (prevchar == c)
			sum += c - '0';
		prevchar = c;
	}
	if (prevchar == firstchar)
		sum += prevchar - '0';
	printf ("sum = %d\n", sum);
	
}
