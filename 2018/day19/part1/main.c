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



int test_reg(long reg)
{
	return reg >= 0 && reg < MAXREGISTER;
}

// All instructions match the op typedef
int op_addr(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param2) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] + machine->registers[instruction->param2];
	return 1;
}
int op_addi(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] + instruction->param2;
	return 1;
}

int op_mulr(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param2) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] * machine->registers[instruction->param2];
	return 1;
}
int op_muli(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] * instruction->param2;
	return 1;
}

int op_banr(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param2) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] & machine->registers[instruction->param2];
	return 1;
}
int op_bani(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] & instruction->param2;
	return 1;
}
	
int op_bori(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] | instruction->param2;
	return 1;
}
int op_borr(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param2) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] | machine->registers[instruction->param2];
	return 1;
}

int op_setr(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1];
	return 1;
}
int op_seti(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = instruction->param1;
	return 1;
}

int op_gtir(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param2) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = instruction->param1 > machine->registers[instruction->param2];
	return 1;
}
int op_gtri(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] > instruction->param2;
	return 1;
}
int op_gtrr(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param2) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] > machine->registers[instruction->param2];
	return 1;
}

int op_eqir(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param2) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = instruction->param1 == machine->registers[instruction->param2];
	return 1;
}
int op_eqri(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] == instruction->param2;
	return 1;
}
int op_eqrr(struct machine* machine, struct instruction* instruction)
{
	if (!test_reg(instruction->param1) ) return 0;
	if (!test_reg(instruction->param2) ) return 0;
	if (!test_reg(instruction->param3) ) return 0;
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


int main ()
{

	struct machine machine;
	memset(&machine, 0, sizeof machine);

	loadprogram(&machine);
	while (run(&machine) == EXITCODE_RUNNING) {
	}

	printf ("part1 : reg [0] = %ld\n", machine.registers[0]);

	// reset all registers
	memset(machine.registers, 0, sizeof machine.registers);
	machine.registers[0] = 1;

	int instructioncount = 0;
	// Let the machine run for a while, after 100 instruction (arbitrary choice)
	// we've definitely passed the initiazation code and
	// we can then examine the number to factor
	while (run(&machine) == EXITCODE_RUNNING && instructioncount++ < 100) {
	}

	// The number to factor is in register 1, we've seen this in the code analysis
	long tofactor = machine.registers[1];
	long factorsum = 0;
	for (long i = 1; i*i <= tofactor; i++) {
		if (tofactor % i == 0) {
			factorsum += i;
			if (i != tofactor / i)
				factorsum += tofactor / i;
		}
	}
	printf ("Factored number = %ld, somoffactors = %ld\n", tofactor, factorsum);


	return 0;
}
