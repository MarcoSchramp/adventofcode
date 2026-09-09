#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*
 * Note: this application assumes that the operations will lead to only a very 
 * limited number of permutations of the letters a-p. The number of permuations
 * is 16! (= 20922789888000). This wouldn't fit in memory for an administration
 * to detect a loop (which could theoretically be after this many).
 * 
 * Apparently the moves only result in a relatively short loop and only 600000 permutations
 * are actually used.
 */

struct outcome {
	long state;
	long long step;
	struct outcome* next;
};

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
	struct outcome* outcome;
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
				current->outcome = NULL;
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
					 current->movedata.partner.programa = buffer[0] - 'a';
					b = buffer;
					parsestate = PARSE_PROGB;
				}
				else
					*(b++) = c;
					
				break;
			case PARSE_PROGB:
				if (c == '\n' || c == ',') {
					*b = 0;
					current->movedata.partner.programb = buffer[0] - 'a';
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
	char *p1 = NULL;
	char *p2 = NULL;
	for (int i = 0; i < MAX_PROG; i++) {
		if (buffer[i] == programa) p1 = buffer+i;
		if (buffer[i] == programb) p2 = buffer+i;
	}
	*p1 = programb;
	*p2 = programa;
}

#define MAXITER 1000000000

long buffertolong(char *buffer)
{
	long result = 0;

	for (int i = 0; i < MAX_PROG; i++)
		result = (result << 4) + buffer[i];
	return result;
}

struct outcome* inlist(struct move* move, long newstate) {
	for (struct outcome* outcome = move->outcome; outcome; outcome = outcome->next)
		if (outcome->state == newstate) return outcome;
	return NULL;
}

void addtolist(struct move* move, long newstate, long long step)
{
	struct outcome* newoutcome = malloc(sizeof *newoutcome);
	newoutcome->next = move->outcome;
	move->outcome = newoutcome;
	newoutcome->state = newstate;
	newoutcome->step = step;
}

struct outcome* findstep(struct move* move, long long step)
{
	for (struct outcome* outcome = move->outcome; outcome; outcome = outcome->next)
		if (outcome->step == step) return outcome;
	return NULL;
}


int main(int argc, char* argv[])
{
	char state[MAX_PROG];

	struct move* movelist = parse();

	for (int i = 0; i < MAX_PROG; i++)
		state[i] = i;


	int iteration ;
	long long step = 0;
	int loop = 1;
	struct move* move;
	struct outcome* startloop;
	for (iteration = 0; loop && iteration < MAXITER; iteration++) {
		for(move = movelist; loop && move; move=move->next) {
			switch (move->movename) {
				case 's': execute_spin(state, move); break;
				case 'x': execute_exchange(state, move); break;
				case 'p': execute_partner(state, move); break;
			}
			step++;
			long newstate = buffertolong(state);
			if (!(startloop = inlist(move, newstate)))
				addtolist(move, newstate, step);
			else
			    loop = 0;
		}
	}
	long long movecount = 0;
	for(move = movelist; move; move=move->next) movecount++;
	long long expectednrofmoves = movecount * MAXITER;
	long long reducedstepnr = startloop->step + (expectednrofmoves - startloop->step) % (step - startloop->step);
	
	for(move = movelist; move; move=move->next) {
		struct outcome* outcome = findstep(move, reducedstepnr);
		if (outcome) {
			for (int i = MAX_PROG - 1; i >= 0 ; i--) {
				state[i] = outcome->state & 0xF;
				outcome->state = outcome->state >> 4;
			}
			for (int i = 0; i < MAX_PROG; i++)
				fputc(state[i] + 'a', stdout);
			fputc('\n', stdout);
		}
	}
}

