
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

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

void calcknot(char *input, unsigned char hexbuffer[S_LENGTH / BYTES_IN_XOR])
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

#define MAXROW 128

int getbit(unsigned char hexbuffer[MAXROW][S_LENGTH / BYTES_IN_XOR], int row, int col)
{
	int index = col / CHAR_BIT;
	int bit = 1 << (7 - col % CHAR_BIT);
	return hexbuffer[row][index] & bit;
}

void clearbit(unsigned char hexbuffer[MAXROW][S_LENGTH / BYTES_IN_XOR], int row, int col)
{
	int index = col / CHAR_BIT;
	int bit = 1 << (7 - col % CHAR_BIT);
	hexbuffer[row][index] = hexbuffer[row][index] & (~bit);
}


struct sweepbit {
	struct sweepbit* next;
	int row;
	int col;
} ;

struct sweepbit* stack = NULL;
void push_sweepbit(int row, int col)
{
	struct sweepbit *sb = malloc (sizeof *sb);
	sb->next = stack;
	stack = sb;
	sb->row = row;
	sb->col = col;
}

struct sweepbit* pop_sweepbit()
{
	if (stack == NULL)
		return NULL;
	struct sweepbit *sb = stack;
	stack = sb->next;
	return sb;
}
	
int sweep(unsigned char hexbuffer[MAXROW][S_LENGTH / BYTES_IN_XOR], int row, int col)
{
	int count = 0;
	push_sweepbit (row, col);
	for (struct sweepbit *sb = pop_sweepbit(); sb; sb = pop_sweepbit()) {
		if (sb-> row >=  0 && sb->row < MAXROW && sb->col >= 0 && sb->col < S_LENGTH / BYTES_IN_XOR * CHAR_BIT) {
			if (getbit(hexbuffer, sb->row, sb->col)) {
				push_sweepbit(sb->row + 1, sb->col);
				push_sweepbit(sb->row - 1, sb->col);
				push_sweepbit(sb->row    , sb->col + 1);
				push_sweepbit(sb->row    , sb->col - 1);
				clearbit(hexbuffer, sb->row, sb->col);
				count++;
			}
		}
		free(sb);
	}
	return count;
}

int countsweep(unsigned char hexbuffer[MAXROW][S_LENGTH / BYTES_IN_XOR])
{
	int count = 0;
	for (int row = 0; row < 128; row++)
		for (int col = 0; col < 128; col++)
			if(sweep(hexbuffer, row, col)) {
				count++;
			}

	return count;
}
		

int main()
{
	unsigned char hexbuffer[MAXROW][S_LENGTH / BYTES_IN_XOR];
	char line[1000];
	fgets(line, sizeof line, stdin);
	

	// Find and remove \n
	char *eol = strchr(line, '\n');
	if (eol)
		*eol = 0;

	for (int row = 0; row < 128; row++) {
		char extendedline [1000];
		snprintf(extendedline, sizeof extendedline, "%-.100s-%d", line, row);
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

		calcknot(extendedline, hexbuffer[row]);

	}
	sweep(hexbuffer, 0, 0);

	int zonecount = countsweep(hexbuffer);
	printf ("Zonecount = %d\n", zonecount);
	return 0;
}

