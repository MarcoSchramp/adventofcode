
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define S_LENGTH 256
#define MAXROUND 64
#define BYTES_IN_XOR 16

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

int main()
{
	unsigned char buffer[S_LENGTH];
	
	for (unsigned int i = 0; i < S_LENGTH; i++)
		buffer[i] = i;
	char line[1000];
	fgets(line, sizeof line, stdin);

	// Find and remove \n
	char *eol = strchr(line, '\n');
	if (!eol)
		eol = line + strlen(line);

	// required sequence 17, 31, 73, 47, 23
	*(eol++) = 17;
	*(eol++) = 31;
	*(eol++) = 73;
	*(eol++) = 47;
	*(eol++) = 23;

	// use zero to terminate
	*(eol++) = 0;

	int skip = 0;
	int offset = 0;
	for (int round = 0; round < MAXROUND; round++) {
		for(char *num = line; *num; ++num) {
			int length = *num;
			process(offset, length, buffer);
			offset = (offset + length + skip) % S_LENGTH;
			skip = (skip + 1) % S_LENGTH;

		}
	}
	unsigned char hexbuffer[S_LENGTH / BYTES_IN_XOR];
	memset (hexbuffer, 0 , sizeof hexbuffer);

	for (int i = 0; i < sizeof hexbuffer; i++)
		for (int j = 0; j < BYTES_IN_XOR; j++) 
		hexbuffer[i] = hexbuffer[i] ^ buffer[i*BYTES_IN_XOR +j];
	for (int i = 0; i < sizeof hexbuffer; i++)
		printf("%02x", (unsigned int) hexbuffer[i]);
	printf("\n");

	return 0;
}

