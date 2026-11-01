#include<stdio.h>
#include<stdlib.h>
#include<string.h>

union parametervalue {
	long reg;
	long value;
};

#define PARAMETERTYPE_UNUSED 0
#define PARAMETERTYPE_REG 1
#define PARAMETERTYPE_VALUE 2

struct parameter {
	int parametertype;
	union parametervalue parametervalue;
};

#define CODE_SND	1
#define	CODE_SET	2
#define CODE_ADD	3
#define	CODE_MUL	4
#define	CODE_MOD	5
#define	CODE_RCV	6
#define	CODE_JGZ	7
#define CODE_SUB	8
#define	CODE_JNZ	9

struct instruction {
	int code;
	struct parameter param1;
	struct parameter param2;
	
	
};

struct queue {
	struct queueitem* first;
	long insertcount;
};

struct queueitem {
	struct queueitem* next;
	long freq;
};

struct machine {
	long registers[26]; /* a-z */
	int ip;
	struct queue* in;
	struct queue* out;
	int mulcount;
};



int prog_size = 0;
struct instruction instructions[1000];

void parseparam(char *p, struct parameter* parameter)
{
	if (strlen(p) == 1 && strstr("abcdefghijklmnopqrstuvwxyz", p)) {
		parameter->parametertype = PARAMETERTYPE_REG;
		parameter->parametervalue.reg = *p - 'a';
	}
	else {
		parameter->parametertype = PARAMETERTYPE_VALUE;
		parameter->parametervalue.value = atoi(p);
	}
}

long getparamrvalue(struct parameter *parameter, struct machine* machine)
{
	if (parameter->parametertype == PARAMETERTYPE_REG) {
		return machine->registers[parameter->parametervalue.reg];
	}
	//else 
	return parameter->parametervalue.value;
}

long* getparamlvalue(struct parameter *parameter, struct machine* machine)
{
	if (parameter->parametertype == PARAMETERTYPE_REG) {
		return &machine->registers[parameter->parametervalue.reg];
	}
	// else 
	exit(-1);
}

void enqueue(struct queue* q, long freq)
{
	struct queueitem** qi = &q->first;
	while (*qi)
		qi = &(*qi)->next;
	*qi = malloc(sizeof **qi);
	(*qi)->next = NULL;
	(*qi)->freq = freq;
	q->insertcount++;
}

#define DEQUEUE_SUCCESS	1
#define DEQUEUE_FAIL	0

int dequeue(struct queue *q, long* freq)
{
	struct queueitem* qi = q->first;
	if (qi == NULL)
		return DEQUEUE_FAIL;
	*freq = qi->freq;
	q->first = qi->next;
	free(qi);
	return DEQUEUE_SUCCESS;
}

#define EXITCODE_END	1
#define EXITCODE_WAIT	2
#define EXITCODE_RUNNING	0
int run(struct machine* machine)
{
	if (machine->ip >= 0 && machine->ip < prog_size) {
		long *lvalue;
		long rvalue;
		switch(instructions[machine->ip].code) {
			case CODE_SND:
				rvalue = getparamrvalue(&instructions[machine->ip].param1, machine);
				enqueue(machine->out, rvalue);
				machine->ip++;
				break;
			case CODE_SET:
				lvalue = getparamlvalue(&instructions[machine->ip].param1, machine);
				rvalue = getparamrvalue(&instructions[machine->ip].param2, machine);
				*lvalue = rvalue;
				machine->ip++;
				break;
			case CODE_ADD:
				lvalue = getparamlvalue(&instructions[machine->ip].param1, machine);
				rvalue = getparamrvalue(&instructions[machine->ip].param2, machine);
				*lvalue += rvalue;
				machine->ip++;
				break;
			case CODE_SUB:
				lvalue = getparamlvalue(&instructions[machine->ip].param1, machine);
				rvalue = getparamrvalue(&instructions[machine->ip].param2, machine);
				*lvalue -= rvalue;
				machine->ip++;
				break;
			case CODE_MUL:
				lvalue = getparamlvalue(&instructions[machine->ip].param1, machine);
				rvalue = getparamrvalue(&instructions[machine->ip].param2, machine);
				*lvalue *= rvalue;
				machine->ip++;
				machine->mulcount++;
				break;
			case CODE_MOD:
				lvalue = getparamlvalue(&instructions[machine->ip].param1, machine);
				rvalue = getparamrvalue(&instructions[machine->ip].param2, machine);
				*lvalue %= rvalue;
				machine->ip++;
				break;
			case CODE_RCV:
				lvalue = getparamlvalue(&instructions[machine->ip].param1, machine);
				if (dequeue(machine->in, lvalue) == DEQUEUE_FAIL)
					return EXITCODE_WAIT;
				machine->ip++;
				printf ("Frequency dequeued = %ld\n", *lvalue);
				break;
			case CODE_JGZ:
				rvalue = getparamrvalue(&instructions[machine->ip].param1, machine);
				if (rvalue > 0) {
					rvalue = getparamrvalue(&instructions[machine->ip].param2, machine);
					machine->ip += rvalue;
				}
				else
					machine->ip++;
				break;
			case CODE_JNZ:
				rvalue = getparamrvalue(&instructions[machine->ip].param1, machine);
				if (rvalue != 0) {
					rvalue = getparamrvalue(&instructions[machine->ip].param2, machine);
					machine->ip += rvalue;
				}
				else
					machine->ip++;
				break;
		}
		return EXITCODE_RUNNING;
	}
	else 
		return EXITCODE_END;
}
void load()
{
	char line[1000];

	while (fgets(line, sizeof line, stdin)!= NULL) {
		char *cmd = strtok(line, " ,\n");
		if (strcmp(cmd, "snd") == 0) {
			instructions[prog_size].code = CODE_SND;
		}
		else if (strcmp(cmd, "set") == 0) {
			instructions[prog_size].code = CODE_SET;
		}
		else if (strcmp(cmd, "add") == 0) {
			instructions[prog_size].code = CODE_ADD;
		}
		else if (strcmp(cmd, "mul") == 0) {
			instructions[prog_size].code = CODE_MUL;
		}
		else if (strcmp(cmd, "mod") == 0) {
			instructions[prog_size].code = CODE_MOD;
		}
		else if (strcmp(cmd, "rcv") == 0) {
			instructions[prog_size].code = CODE_RCV;
		}
		else if (strcmp(cmd, "jgz") == 0) {
			instructions[prog_size].code = CODE_JGZ;
		}
		else if (strcmp(cmd, "jnz") == 0) {
			instructions[prog_size].code = CODE_JNZ;
		}
		else if (strcmp(cmd, "sub") == 0) {
			instructions[prog_size].code = CODE_SUB;
		}
		else {
			printf ("Parse error: command \"%s\" not recognized at line %d\n", cmd, prog_size + 1);
		}
		char* p1 = strtok(NULL, " ,\n");
		parseparam(p1, &instructions[prog_size].param1);
		if (instructions[prog_size].code != CODE_SND && instructions[prog_size].code != CODE_RCV)  {
			char* p2 = strtok(NULL, " ,\n");
			parseparam(p2, &instructions[prog_size].param2);
		}
		prog_size++;
	}
}

int main (int argc, char* argv[])
{
	load();
	struct machine machine1;
	memset(&machine1, 0, sizeof machine1);

	// I just copied to machine code of exercise 18 (which modeled a dual core system)
	// and removed the second core.
	struct queue m1tom2;
	struct queue m2tom1;
	m1tom2.first = NULL;
	m1tom2.insertcount = 0;
	m2tom1.first = NULL;
	m2tom1.insertcount = 0;
	machine1.out = &m1tom2;
	machine1.in = &m2tom1;
	machine1.mulcount = 0;

	machine1.registers[0] = 1;

	printf ("Prog_size = %d\n", prog_size);
	while (1) {
		int exitcode_m1 = run(&machine1);
		if (exitcode_m1 == EXITCODE_END) {
			printf("Program end reached\n");
			break;
		}
		if (exitcode_m1 == EXITCODE_WAIT) {
			printf("Program end deadlock\n");
			break;
		}
		// Not done, let's go on....
	}
	printf ("Mulcount = %d\n", machine1.mulcount);

	return 0;
}
