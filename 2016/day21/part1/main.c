

#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#define MAXLENGTH 100;

void swap_position(char* buffer, int pos1, int pos2)
{
	char c = buffer[pos1];
	buffer[pos1] = buffer[pos2];
	buffer[pos2] = c;
}

void swap_letter(char* buffer, char c1, char c2)
{
	for (char *c = buffer; *c; c++) {
		if(*c == c1) *c = c2;	
		else if (*c == c2) *c = c1;
	}
}

void rotate_left(char *buffer, int count)
{
	int l =  strlen(buffer);
	char *tmp = malloc (l+1);
	for(;count; count--) {
		sprintf(tmp, "%-*.*s%c", l-1, l-1, buffer+1, *buffer);
		strcpy(buffer, tmp);
	}
	free(tmp);
}

void rotate_right(char *buffer, int count)
{
	int l =  strlen(buffer);
	char *tmp = malloc (l+1);
	for(; count; count--) {
		sprintf(tmp, "%c%-*.*s", buffer[l-1], l-1, l-1, buffer);
		strcpy(buffer, tmp);
	}
	free(tmp);
}

void rotate_letter(char *buffer, char c)
{
	int pos = strchr(buffer, c) - buffer;
	if (pos >= 4) pos++;
	pos++;
	rotate_right(buffer, pos);
}


void reverse_pos(char *buffer, int from, int to)
{
	char *tmp = strdup(buffer);
	for (int i = 0; i + from <= to; i++)
		tmp[from+i] = buffer[to - i];
	strcpy(buffer, tmp);
	free(tmp);
}

char removechar(char *buffer, int index)
{
	char c = buffer[index];
	while(buffer[index]) {
		buffer[index] = buffer[index+1];
		index++;
	}
	return c;
}

void insertchar(char*buffer, int index, char c)
{
	char *insertpoint = buffer+index;
	char *end = buffer + strlen(buffer);
	while (end >= insertpoint) {
		end[1] = end[0];
		end--;
	}
	*insertpoint = c;
}

void move_xy(char *buffer, int from, int to)
{
	insertchar(buffer, to, removechar(buffer, from));
}

int main(int argc, char* argv[])
{
	char* password = strdup("abcdefgh");

	printf ("%s\n", password);
	swap_position(password, 1, 6);
	printf ("%s\n", password);
	swap_letter(password, 'b', 'g');
	printf ("%s\n", password);
	rotate_left(password, 3);
	printf ("%s\n", password);
	rotate_right(password, 3);
	printf ("%s\n", password);
	rotate_letter(password, 'a');
	printf ("%s\n", password);
	rotate_letter(password, 'd');
	printf ("%s\n", password);
	rotate_letter(password, 'b');
	printf ("%s\n", password);
	reverse_pos(password, 2, 5);
	printf ("%s\n", password);
	reverse_pos(password, 2, 5);
	printf ("%s\n", password);
	removechar(password, 2);
	printf ("%s\n", password);
	insertchar(password, 2, 'c');
	printf ("%s\n", password);
	move_xy(password, 1, 6);
	printf ("%s\n", password);
	move_xy(password, 6, 1);
	printf ("%s\n", password);

	char line[200];
	int i1, i2;
	char c1, c2;
	while (fgets(line, sizeof(line), stdin) != NULL) {
		printf("%s", line);
		if (sscanf(line, "swap position %d with position %d", &i1, &i2) == 2)
			swap_position(password, i1, i2);
		else if (sscanf(line, "swap letter %c with letter %c", &c1, &c2) == 2)
			swap_letter(password, c1, c2);
		else if (sscanf(line, "rotate left %d", &i1) == 1)
			rotate_left(password, i1);
		else if (sscanf(line, "rotate right %d", &i1) == 1)
			rotate_right(password, i1);
		else if (sscanf(line, "rotate based on position of letter %c", &c1) == 1)
			rotate_letter(password, c1);
		else if (sscanf(line, "reverse positions %d through %d", &i1, &i2) == 2)
			reverse_pos(password, i1, i2);
		else if (sscanf(line, "move position %d to position %d", &i1, &i2) == 2)
			move_xy(password, i1, i2);

		printf ("%s\n", password);
			
	}
	return 0;
}
