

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
	int shift = 0;
	if (pos % 2) {
		// odd positions 
		shift = (pos + 1)/2;
	}
	else {
		if (pos == 0) shift = 9;
		if (pos == 2) shift = 6;
		if (pos == 4) shift = 7;
		if (pos == 6) shift = 8;
	}
	rotate_left(buffer, shift);
	
#if 0
	int pos = strchr(buffer, c) - buffer;
	if (pos >= 4) pos++;
	//
		pos = 4 -> shift = 6 --> ends at 10 mod 8 = 2
		pos = 5 -> shift = 7 --> ends at 12 mod 8 = 4
		pos = 6 -> shift = 8 --> ends at 14 -> mod 8 = 6
		pos = 7 -> shift = 9 --> ends at 16 -> mod 8 = 0
	pos++;
	rotate_right(buffer, pos);
#endif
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

struct command {
	char line[200];
	struct command* next;
};

int main(int argc, char* argv[])
{
	char* password = strdup("fbgdceah");
	struct command* list = NULL;

	char line[200];
	int i1, i2;
	char c1, c2;
	while (fgets(line, sizeof(line), stdin) != NULL) {
		struct command* new = malloc(sizeof *new);
		strcpy(new->line, line);
		new->next = list;
		list = new;
	}

	for (struct command* command = list; command; command = command->next) {
		
		if (sscanf(command->line, "swap position %d with position %d", &i1, &i2) == 2)
			swap_position(password, i1, i2);
		else if (sscanf(command->line, "swap letter %c with letter %c", &c1, &c2) == 2)
			swap_letter(password, c1, c2);
		else if (sscanf(command->line, "rotate left %d", &i1) == 1)
			rotate_right(password, i1);
		else if (sscanf(command->line, "rotate right %d", &i1) == 1)
			rotate_left(password, i1);
		else if (sscanf(command->line, "rotate based on position of letter %c", &c1) == 1)
			rotate_letter(password, c1);
		else if (sscanf(command->line, "reverse positions %d through %d", &i1, &i2) == 2)
			reverse_pos(password, i1, i2);
		else if (sscanf(command->line, "move position %d to position %d", &i1, &i2) == 2)
			move_xy(password, i2, i1);
	}
	printf ("%s\n", password);
	return 0;
}
