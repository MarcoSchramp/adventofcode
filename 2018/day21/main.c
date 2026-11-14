#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

// forward declaration of struct instruction
struct instruction;
struct machine;

// Typedef for generic function that executes an instruction
// function must return 1 on success, 0 on failure
typedef int (*op)(struct machine* machine, struct instruction * instruction);

struct instruction {
	op op;
	long param1;
	long param2;
	long param3;
};

#define MAXINSTRUCTION 16
#define MAXREGISTER 6
#define PROG_MAX 2000

struct machine {
	long registers[MAXREGISTER];
	int ipreg; // Indicates which register is used for IP
};



// All instructions match the op typedef
int op_addr(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] + machine->registers[instruction->param2];
	return 1;
}
int op_addi(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] + instruction->param2;
	return 1;
}

int op_mulr(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] * machine->registers[instruction->param2];
	return 1;
}
int op_muli(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] * instruction->param2;
	return 1;
}

int op_banr(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] & machine->registers[instruction->param2];
	return 1;
}
int op_bani(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] & instruction->param2;
	return 1;
}
	
int op_bori(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] | instruction->param2;
	return 1;
}
int op_borr(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] | machine->registers[instruction->param2];
	return 1;
}

int op_setr(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1];
	return 1;
}
int op_seti(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = instruction->param1;
	return 1;
}

int op_gtir(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = instruction->param1 > machine->registers[instruction->param2];
	return 1;
}
int op_gtri(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] > instruction->param2;
	return 1;
}
int op_gtrr(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] > machine->registers[instruction->param2];
	return 1;
}

int op_eqir(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = instruction->param1 == machine->registers[instruction->param2];
	return 1;
}
int op_eqri(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] == instruction->param2;
	return 1;
}
int op_eqrr(struct machine* machine, struct instruction* instruction)
{
	machine->registers[instruction->param3] = machine->registers[instruction->param1] == machine->registers[instruction->param2];
	return 1;
}

struct {
	op op;
	char* opcode;
} realoperations[] = {
	{ op_bori, "bori" },
	{ op_borr, "borr" },
	{ op_addi, "addi" },
	{ op_muli, "muli" },
	{ op_addr, "addr" },
	{ op_bani, "bani" },
	{ op_gtri, "gtri" },
	{ op_setr, "setr" },
	{ op_gtrr, "gtrr" },
	{ op_seti, "seti" },
	{ op_eqir, "eqir" },
	{ op_eqrr, "eqrr" },
	{ op_mulr, "mulr" },
	{ op_eqri, "eqri" },
	{ op_gtir, "gtir" },
	{ op_banr, "banr" }
};

int prog_size = 0;
struct instruction instructions[PROG_MAX];

#define EXITCODE_END	1
#define EXITCODE_RUNNING	0

void printmachine(struct machine* machine)
{
	printf("ip = %ld	", machine->registers[machine->ipreg]);
	for (int i = 0; i < MAXREGISTER; i++) 
		printf("%d = %12ld ", i, machine->registers[i]);
	printf ("\n");
}

int run(struct machine* machine)
{
	// Get the register with the IP
	int ipreg = machine->ipreg;

	if (machine->registers[ipreg] >= 0 && machine->registers[ipreg] < prog_size) {
		int ip = machine->registers[ipreg];
		int result = instructions[ip].op(machine, &instructions[ip]);
		if (!result) {
			fprintf(stderr, "Operation failed during run\n");
			exit(1);
		}
		machine->registers[ipreg]++;
		return EXITCODE_RUNNING;
	}
	else 
		return EXITCODE_END;
}

void loadprogram(struct machine* machine)
{
	char line[1000];
	char opcode[5];
	while (fgets(line, sizeof line, stdin)!= NULL) {
		struct instruction new;
		if (sscanf(line, "%4s%ld%ld%ld", opcode, &new.param1, &new.param2, &new.param3) == 4) {
			new.op = NULL;
			if (prog_size >= PROG_MAX)  {
				fprintf(stderr, "Program too large\n");	
				exit(1);
			}

			for (int i =0 ;i < MAXINSTRUCTION; i++)
				if (!strcmp(opcode, realoperations[i].opcode))
					new.op = realoperations[i].op;
			if (new.op == NULL) {
				fprintf (stderr, "Illegal instruction in input\n");
				exit(EXIT_FAILURE);
			}
			instructions[prog_size++] = new;
		}
		else {
			int ipreg;
			if (sscanf(line, "#ip %d", &ipreg) == 1) {
				if (ipreg <0 || ipreg >= MAXREGISTER) {
					fprintf(stderr, "Register for IP not in range\n");
					exit(EXIT_FAILURE);
				}
				machine->ipreg = ipreg;
			}
		}
				
	}
	
}

long* foundlist =  NULL;
size_t listsize = 0;
size_t maxlist = 0;

int addtofoundlist(long v)
{
	for (int i = 0; i < maxlist; i++)
		if (foundlist[i] == v)
			return 1;

	if (maxlist == listsize) {
		listsize += 1024;
		foundlist = realloc(foundlist, listsize * sizeof *foundlist);
	}
	foundlist[maxlist++] = v;

	return 0;
}
	
	

int main ()
{

	struct machine machine;

	memset(&machine, 0, sizeof machine);
	loadprogram(&machine);
	
	
	// Reset machine
	long loopvalue = 0;
	while (run(&machine) == EXITCODE_RUNNING) {
		if (machine.registers[machine.ipreg] == 29) {
			printf ("First hit is when register 0 is set to %ld\n", machine.registers[1]);
			loopvalue = machine.registers[1];
			addtofoundlist(loopvalue);
			break;
		}
	}
	
	long lastvalue = loopvalue;
	while (run(&machine) == EXITCODE_RUNNING) {
		if (machine.registers[machine.ipreg] == 29) {
			long newlastvalue = machine.registers[1];
			if (addtofoundlist(newlastvalue)) {
				printf ("Longest run with input value %ld\n", lastvalue);
				break;
			}
			lastvalue = machine.registers[1];
		}
	}

	return 0;
}
