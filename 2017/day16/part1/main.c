#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct move {
	struct move* next;
	char movename;
	union {
		int spinlength;
		struct {
			int posa;
			int posb;
		} exchange;
		struct {
			char programa;
			char programb;
		} partner;
	} movedata;
};

#define PARSE_MOVE 1
#define PARSE_SPINLENGTH 2
#define PARSE_POSA 3
#define PARSE_POSB 4
#define PARSE_PROGA 5
#define PARSE_PROGB 6


struct move* parse()
{
	char buffer[10];
	char *b;
	int parsestate = PARSE_MOVE;
	struct move* movelist = NULL;
	struct move** appendpoint = &movelist;
	struct move* current = NULL;
	

	while (1) {
		int c = fgetc(stdin);
		if (c == EOF)
			return movelist;
		switch (parsestate) {
			case PARSE_MOVE:
				*appendpoint = malloc (sizeof **appendpoint);
				current = *appendpoint;
				current->next =  NULL;
				current->movename = c;
				appendpoint = &current->next;
				if (c == 's') parsestate = PARSE_SPINLENGTH;
				if (c == 'x') parsestate = PARSE_POSA;
				if (c == 'p') parsestate = PARSE_PROGA;
				b = buffer;
				*b = 0;
				break;
			case PARSE_SPINLENGTH:
				if (c == '\n' || c == ',') {
					*b = 0;
					current->movedata.spinlength = atoi(buffer);
					b = buffer;
					parsestate = PARSE_MOVE;
				}
				else
					*(b++) = c;
				break;
			case PARSE_POSA:
				if (c == '\n' || c == '/') {
					*b = 0;
					current->movedata.exchange.posa = atoi(buffer);
					b = buffer;
					parsestate = PARSE_POSB;
				}
				else
					*(b++) = c;
				break;
			case PARSE_POSB:
				if (c == '\n' || c == ',') {
					*b = 0;
					current->movedata.exchange.posb = atoi(buffer);
					b = buffer;
					parsestate = PARSE_MOVE;
				}
				else
					*(b++) = c;
				break;
			case PARSE_PROGA:
				if (c == '\n' || c == '/') {
					*b = 0;
					current->movedata.partner.programa = buffer[0];
					b = buffer;
					parsestate = PARSE_PROGB;
				}
				else
					*(b++) = c;
					
				break;
			case PARSE_PROGB:
				if (c == '\n' || c == ',') {
					*b = 0;
					current->movedata.partner.programb = buffer[0];
					b = buffer;
					parsestate = PARSE_MOVE;
				}
				else
					*(b++) = c;
					
				break;
		}
	}
		
	return movelist;
}


#define MAX_PROG 16


void execute_spin(char* buffer, struct move* move)
{
	char tmpstate[MAX_PROG];
	for (int i = 0; i < MAX_PROG; i++)
		tmpstate[i] = buffer[(MAX_PROG - move->movedata.spinlength + i) % MAX_PROG];
	for (int i = 0; i < MAX_PROG; i++)
		buffer[i] = tmpstate[i];
	
}

void execute_exchange(char *buffer, struct move* move)
{
	char c = buffer[move->movedata.exchange.posa];
	buffer[move->movedata.exchange.posa] = buffer[move->movedata.exchange.posb];
	buffer[move->movedata.exchange.posb] = c;
}

void execute_partner(char *buffer, struct move* move)
{
	char programa = move->movedata.partner.programa;
	char programb = move->movedata.partner.programb;
	printf ("Partner %c with %c\n", programa, programb);
	char *p1 = NULL;
	char *p2 = NULL;
	for (int i = 0; i < MAX_PROG; i++) {
		if (buffer[i] == programa) p1 = buffer+i;
		if (buffer[i] == programb) p2 = buffer+i;
	}
	*p1 = programb;
	*p2 = programa;
}

int main(int argc, char* argv[])
{
	char state[MAX_PROG];

	struct move* movelist = parse();

	for (int i = 0; i < MAX_PROG; i++)
		state[i] = 'a' + i;

	for(struct move* move = movelist; move; move=move->next) {
		switch (move->movename) {
			case 's': execute_spin(state, move); break;
			case 'x': execute_exchange(state, move); break;
			case 'p': execute_partner(state, move); break;
		}
	}
	for (int i = 0; i < MAX_PROG; i++)
		fputc(state[i], stdout);
	fputc('\n', stdout);
}

