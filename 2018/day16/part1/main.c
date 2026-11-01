#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct instruction {
	int code;
	long param1;
	long param2;
	long param3;
};

#define MAXINSTRUCTION 16
#define MAXREGISTER 4
struct machine {
	long registers[MAXREGISTER]; 
};


// Typedef for generic function that executes an instruction
// function must return 1 on success, 0 on failure
typedef int (*op)(struct machine* machine, struct instruction * instruction);


// test if register number is in range
int test(int reg)
{
	return reg >= 0 && reg < MAXREGISTER;
}

// All instructions implemented to match the op typedef
int op_addr(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param2) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] + machine->registers[instruction->param2];
	return 1;
}
int op_addi(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] + instruction->param2;
	return 1;
}

int op_mulr(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param2) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] * machine->registers[instruction->param2];
	return 1;
}
int op_muli(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] * instruction->param2;
	return 1;
}

int op_banr(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param2) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] & machine->registers[instruction->param2];
	return 1;
}
int op_bani(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] & instruction->param2;
	return 1;
}
	
int op_bori(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] | instruction->param2;
	return 1;
}
int op_borr(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param2) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] | machine->registers[instruction->param2];
	return 1;
}

int op_setr(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1];
	return 1;
}
int op_seti(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = instruction->param1;
	return 1;
}

int op_gtir(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param2) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = instruction->param1 > machine->registers[instruction->param2];
	return 1;
}
int op_gtri(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] > instruction->param2;
	return 1;
}
int op_gtrr(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param2) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] > machine->registers[instruction->param2];
	return 1;
}

int op_eqir(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param2) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = instruction->param1 == machine->registers[instruction->param2];
	return 1;
}
int op_eqri(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] == instruction->param2;
	return 1;
}
int op_eqrr(struct machine* machine, struct instruction* instruction)
{
	if (!test(instruction->param1) ) return 0;
	if (!test(instruction->param2) ) return 0;
	if (!test(instruction->param3) ) return 0;
	machine->registers[instruction->param3] = machine->registers[instruction->param1] == machine->registers[instruction->param2];
	return 1;
}

// A nice jumptable
op operationslist[MAXINSTRUCTION] = 
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr };


void loadtests()
{
	char line[1000];
	int threesuccesscount = 0;

	while (fgets(line, sizeof line, stdin)!= NULL) {
		if (strlen(line) < 3) // To short, so exit processing
			break;
		struct machine before;
		struct machine after;
		struct instruction instruction;

		sscanf (line, "Before: [%ld,%ld,%ld,%ld]", before.registers, before.registers+1, before.registers+2, before.registers+3);

		fgets(line, sizeof line, stdin);
		sscanf(line, "%d%ld%ld%ld", &instruction.code, &instruction.param1, &instruction.param2, &instruction.param3);

		fgets(line, sizeof line, stdin);
		sscanf (line, "After: [%ld,%ld,%ld,%ld]", after.registers, after.registers+1, after.registers+2, after.registers+3);

		// Skip empty line
		fgets(line, sizeof line, stdin);

		int successcount = 0;
		for (int oper = 0; oper < MAXINSTRUCTION; oper++) {

			struct machine init = before;
			int success = operationslist[oper](&init, &instruction);

			// Compare register values, only when succesfull operation
			if (success) {
				for (int j = 0; j < MAXREGISTER ; j++)
					if (init.registers[j] != after.registers[j])
						success = 0;
			}
			successcount += success;

		}
		if (successcount >= 3)
			threesuccesscount++;
	}
	printf ("%d test have 3 or more matches\n", threesuccesscount);
}

int main (int argc, char* argv[])
{
	loadtests();
	return 0;
}
