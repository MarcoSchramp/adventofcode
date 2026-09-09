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

struct instruction {
	int code;
	struct parameter param1;
	struct parameter param2;
	
	
};

long registers[26]; /* a-z */
long freq;

int prog_size = 0;
struct instruction instructions[1000];
int ip = 0;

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

long getparamrvalue(struct parameter *parameter)
{
	if (parameter->parametertype == PARAMETERTYPE_REG) {
		return registers[parameter->parametervalue.reg];
	}
	else if (parameter->parametertype == PARAMETERTYPE_VALUE) {
		return parameter->parametervalue.value;
	}
	else {
		printf ("rvalue reference: UNUSED PARAMETER at %d\n", ip);
		exit(-1);
	}
}

long* getparamlvalue(struct parameter *parameter)
{
	if (parameter->parametertype == PARAMETERTYPE_REG) {
		return &registers[parameter->parametervalue.reg];
	}
	else if (parameter->parametertype == PARAMETERTYPE_VALUE) {
		exit(-1);
	}
	else {
		printf ("lvalue reference: UNUSED PARAMETER at %d\n", ip);
		exit(-1);
	}
}


void run()
{
	while (ip >= 0 && ip < prog_size) {
		long *lvalue;
		long rvalue;
		switch(instructions[ip].code) {
			case CODE_SND:
				freq = getparamrvalue(&instructions[ip].param1);
				ip++;
				break;
			case CODE_SET:
				lvalue = getparamlvalue(&instructions[ip].param1);
				rvalue = getparamrvalue(&instructions[ip].param2);
				*lvalue = rvalue;
				ip++;
				break;
			case CODE_ADD:
				lvalue = getparamlvalue(&instructions[ip].param1);
				rvalue = getparamrvalue(&instructions[ip].param2);
				*lvalue += rvalue;
				ip++;
				break;
			case CODE_MUL:
				lvalue = getparamlvalue(&instructions[ip].param1);
				rvalue = getparamrvalue(&instructions[ip].param2);
				*lvalue *= rvalue;
				ip++;
				break;
			case CODE_MOD:
				lvalue = getparamlvalue(&instructions[ip].param1);
				rvalue = getparamrvalue(&instructions[ip].param2);
				*lvalue %= rvalue;
				ip++;
				break;
			case CODE_RCV:
				lvalue = getparamlvalue(&instructions[ip].param1);
				*lvalue = freq;
				ip++;
				printf ("Frequency recovered = %ld\n", freq);
				break;
			case CODE_JGZ:
				rvalue = getparamrvalue(&instructions[ip].param1);
				if (rvalue > 0) {
					rvalue = getparamrvalue(&instructions[ip].param2);
					ip += rvalue;
				}
				else
					ip++;
				break;
		}
	}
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
	printf ("Prog_size = %d\n", prog_size);
	run();

	return 0;
}
