
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define S_LENGTH 256
#define MAXROUND 64
#define BYTES_IN_XOR 16
#define BUFFERSIZE (S_LENGTH / BYTES_IN_XOR)


void process (int offset, int length, unsigned char source[])
{
	unsigned char tmp[S_LENGTH];
	// First copy the entire range
	memcpy (tmp, source, S_LENGTH *sizeof *source);
	
	// Then overwrite the reversed range
	for (int i = 0; i < length; i++)
	{
		tmp[(offset + i) % S_LENGTH] = source[ (offset + length -i - 1) % S_LENGTH];
	}

	// Copy back into original buffer
	memcpy (source, tmp, S_LENGTH *sizeof *source);
}

char* ctob(unsigned char c)
{
	static char buf[9];
	buf[8] = 0;
	for (int i = 0; i < 8; i++)
		buf[7-i] = c & (1 << i) ? '1' : '0';
	return buf;
}

int countbits(unsigned char c)
{
	int count = 0;
	for (; c ; c = c >> 1)
		if (c & 1) count++;
	return count;
}

void calcknot(char *input, unsigned char *hexbuffer)
{
	// init buffer (unknotted)
	unsigned char buffer[S_LENGTH];
	for (unsigned int i = 0; i < S_LENGTH; i++)
		buffer[i] = i;

	// permutate a lot based of buffer input
	int skip = 0;
	int offset = 0;
	for (int round = 0; round < MAXROUND; round++) {
		for(char *num = input; *num; ++num) {
			int length = *num;
			process(offset, length, buffer);
			offset = (offset + length + skip) % S_LENGTH;
			skip = (skip + 1) % S_LENGTH;

		}
	}

	// Calculate signature based on permutated list
	memset (hexbuffer, 0 , BUFFERSIZE * sizeof *hexbuffer);

	for (int i = 0; i < BUFFERSIZE; i++)
		for (int j = 0; j < BYTES_IN_XOR; j++) 
		hexbuffer[i] = hexbuffer[i] ^ buffer[i*BYTES_IN_XOR +j];
}

int main()
{
	unsigned char hexbuffer[S_LENGTH / BYTES_IN_XOR];
	char line[1000];
	int count = 0;
	fgets(line, sizeof line, stdin);

	// Find and remove \n
	char *eol = strchr(line, '\n');
	if (eol)
		*eol = 0;

	for (int row = 0; row < 128; row++) {
		char extendedline [1000];
		snprintf(extendedline, sizeof extendedline, "%-.100s-%d", line, row);
		printf("%s - ", extendedline);
		for (eol = extendedline; *eol; eol++)
			;
		// required sequence 17, 31, 73, 47, 23
		*(eol++) = 17;
		*(eol++) = 31;
		*(eol++) = 73;
		*(eol++) = 47;
		*(eol++) = 23;

		// use zero to terminate
		*(eol++) = 0;

		int rowcount = 0;
		calcknot(extendedline, hexbuffer);
		for (int i = 0; i < sizeof hexbuffer; i++) {
		//	printf("%02x", (unsigned int) hexbuffer[i]);
			printf("%s ", ctob(hexbuffer[i]));
			int cellcount  = countbits(hexbuffer[i]);
			rowcount += cellcount;
		}
		count += rowcount;
		printf (" - (%3d - %5d)", rowcount, count);
		printf("\n");
	}

	return 0;
}

