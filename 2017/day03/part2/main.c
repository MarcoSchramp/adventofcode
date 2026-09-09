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

#define MIDX 50
#define MIDY 50
#define MAXX 100
#define MAXY 100
long sumgrid[MAXX][MAXY];


int main(int argc, char* argv[])
{
	memset(sumgrid,0, sizeof sumgrid);

	sumgrid[MIDX][MIDY] = 1;

	long target = 0;
	if (argc > 1)
		target = atol(argv[1]);
	for (long t = 2; t < MAXX * MAXY; t++) {
		int x;
		int y;
		calcpos(t, &x, &y);
		long sum =
			sumgrid[MIDX + x + 1][MIDY + y + 0] +
			sumgrid[MIDX + x + 0][MIDY + y + 1] +
			sumgrid[MIDX + x - 1][MIDY + y + 0] +
			sumgrid[MIDX + x + 0][MIDY + y - 1] +
			sumgrid[MIDX + x + 1][MIDY + y + 1] +
			sumgrid[MIDX + x - 1][MIDY + y + 1] +
			sumgrid[MIDX + x + 1][MIDY + y - 1] +
			sumgrid[MIDX + x - 1][MIDY + y - 1];	
		sumgrid[MIDX + x][MIDY + y] = sum;	
		printf ("%d, %d -> Sum = %ld\n", x, y, sum);
		if (sum > target) {
			break;
		}
	}
		
	return 0;
}

	

	
