
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define S_LENGTH 256

void process (int offset, int length, int source[])
{
	int tmp[S_LENGTH];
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
	int buffer[S_LENGTH];
	
	for (int i = 0; i < S_LENGTH; i++)
		buffer[i] = i;
	char line[1000];
	fgets(line, sizeof line, stdin);

	char sep[] = " ,\n";
	int skip = 0;
	int offset = 0;
	for(char *num = strtok(line, sep); num; num = strtok(NULL, sep))
	{
		int length = atoi(num);
		
	 	process(offset, length, buffer);
		offset += length + skip;
		skip++;
	}
	printf ("result = %d", buffer[0]*buffer[1]);
	return 0;
}

