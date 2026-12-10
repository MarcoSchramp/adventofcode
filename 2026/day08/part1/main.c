#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include <math.h>

#if 1
char *base = "thbdfwsv";
const int start = 1458;
const int length = 16;
const uint64_t longlength = 100000000000000;
#else
char *base = "abcde";
const int start = 60;
const int length = 8;
#endif

#define MAXLENGTH 1500
char resultbuffer [MAXLENGTH];

int main(void)
{
	strcpy (resultbuffer, base);
	char *readpoint = resultbuffer;
	char *insertionpoint = resultbuffer+ strlen(resultbuffer);
	int len = 1;
	while (insertionpoint - resultbuffer < start + length) {
		for (int i = 0; i < len; i++) {
			*(insertionpoint + i) = *(readpoint +len -i -1);
		}
		insertionpoint += len;
		readpoint ++;
		len++;
		printf ("%2d: %*.*s\n", len, (int) (insertionpoint - resultbuffer), (int)( insertionpoint - resultbuffer), resultbuffer);
	}
	printf ("%*.*s\n", (int) (insertionpoint - resultbuffer), (int)( insertionpoint - resultbuffer), resultbuffer);
	printf ("%*.*s\n", length, length, resultbuffer + start - 1);

	// Good to know: iteration N writes at location strlen(base) + N*(N+1)/2
	// So in oder to know what to write at position 100000000000000, we copy from position
	
	// We moeten hier even aan rekenen, maar ik hoef maar een kleine buffer uit te rekenen...
	// Two write the buffer on the far position, it reads from the memory it gets from read
	long readpos1 = (-1.0+sqrt(-1-4*1.0*longlength - strlen(base)))/2.0;
	long readpos2 = (-1.0+sqrt(-1-4*1.0*readpos1)/2.0;

	// note readpos2 is in the between 5300 and 5400
	// These are very low numbers

	long writepos2 = (readpos2*readpos2 + readpos2) / 2;
	long writepos1= (writepos2*writepos2 + writepos2) / 2;
	


	
	return 0;
}

