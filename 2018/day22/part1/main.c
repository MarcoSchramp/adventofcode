#include <stdio.h>
#include <stdlib.h>

#if 1
#define TARGET_X 14
#define TARGET_Y 778
#define DEPTH 11541
#else
#define TARGET_X 10
#define TARGET_Y 10
#define DEPTH 510
#endif

#define MAX_X (TARGET_X + 6)
#define MAX_Y (TARGET_Y + 6)


long geoindex[MAX_X][MAX_Y];
long erosionlevel[MAX_X][MAX_Y];
long cavetype[MAX_X][MAX_Y];

long calcerosion(long geoindex)
{
	return (geoindex + DEPTH) % 20183;
}

void fillmap()
{
	geoindex[0][0] = 0;
	erosionlevel[0][0] = calcerosion(geoindex[0][0]);
	cavetype[0][0] = erosionlevel[0][0] % 3;

	for (int x = 1; x < MAX_X; x++) {
		geoindex[x][0] = x * 16807;
		erosionlevel[x][0] = calcerosion(geoindex[x][0]);
		cavetype[x][0] = erosionlevel[x][0] % 3;
	}
	for (int y = 1; y < MAX_Y; y++) {
		geoindex[0][y] = y * 48271;
		erosionlevel[0][y] = calcerosion(geoindex[0][y]);
		cavetype[0][y] = erosionlevel[0][y] % 3;
	}

	for (int x = 1; x < MAX_X; x++)
		for (int y = 1; y < MAX_Y; y++) {
			geoindex[x][y] = erosionlevel[x-1][y]*erosionlevel[x][y-1] ; 
			erosionlevel[x][y] = calcerosion(geoindex[x][y]);
			cavetype[x][y] = erosionlevel[x][y] % 3;
	}

	geoindex[TARGET_X][TARGET_Y] = 0;
	erosionlevel[TARGET_X][TARGET_Y] = calcerosion(geoindex[TARGET_X][TARGET_Y]);
	cavetype[TARGET_X][TARGET_Y] = erosionlevel[TARGET_X][TARGET_Y] % 3;
}

void printcavetypemap()
{
	for (int y = 0 ; y  < MAX_Y; y++) {
		for (int x = 0 ; x  < MAX_X; x++) {
			switch(cavetype[x][y]) {
			case 0 : putchar('.'); break;
			case 1 : putchar('='); break;
			case 2 : putchar('|'); break;
			}
		}
		putchar('\n');
	}
}

long sumcavetype()
{
	long sum = 0;
	for (int y = 0 ; y  <= TARGET_Y; y++) 
		for (int x = 0 ; x  <= TARGET_X; x++) 
			sum += cavetype[x][y];
	return sum;
}

	
int main()
{
	fillmap();
	printcavetypemap();
	printf ("Total risk level = %ld\n", sumcavetype());
	return 0;
}
