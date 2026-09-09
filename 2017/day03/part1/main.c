#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


void calcpos(long target, int* result_x, int* result_y)
{
	long sqr = (long) floor(sqrt(target));
	int x;
	int y;
	if (sqr % 2 == 1) {
		x = (sqr - 1) / 2;
		y = (sqr - 1) / 2;
		long remainder = target - sqr*sqr;
		if (remainder > 0) {
			x = x +1;
			remainder--;
			if (remainder < sqr)
				y = y - remainder;
			else {
				y = y - sqr;
				x = x - remainder + sqr;
			}
		}
	}
	else {
		x= -(sqr/2) + 1;
		y = -(sqr/2);
		long remainder = target - sqr*sqr;
		if (remainder > 0) {
			x = x - 1;
			remainder--;
			if (remainder < sqr)
				y = y + remainder;
			else {
				y = y + sqr;
				x = x + remainder - sqr;
			}
		}
	}
	*result_x = x;
	*result_y = y;
}

int main(int argc, char* argv[])
{
	long target = 0;
	if (argc > 1)
		target = atol(argv[1]);
	int x;
	int y;
	calcpos(target, &x, &y);
	int distance = (x < 0 ? -x : x ) + (y < 0 ? -y : y);
	printf ("Distance %d\n", distance);
	

	
	return 0;
}

	

	
