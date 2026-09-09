
#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[])
{
	char buffer[10240];
	int sum=0;

	fgets(buffer, sizeof buffer, stdin);
	char *newline = strchr(buffer, '\n');
	if (newline) *newline = 0;

	int bufferlen = strlen(buffer);
	int midbuffer = bufferlen/2;
	for(int i =0 ;i < bufferlen; i++)
		if (buffer[i] == buffer[(i + midbuffer) % bufferlen])
			sum += buffer[i] - '0';

	printf ("sum = %d\n", sum);
	return 0;
}
