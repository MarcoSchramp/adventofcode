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
#define PROG_MAX 2000

struct machine {
	long registers[MAXREGISTER];
	int ip;
};


// Typedef for generic function that executes an instruction
// function must return 1 on success, 0 on failure
typedef int (*op)(struct machine* machine, struct instruction * instruction);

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


// Initially we map all opcodes to all operations
// During testing, a failed test will set the operation for that opcode to NULL
// Later a sweep will eliminate others
// When executing the program, each opcode should map to one operation
op operationsmap [MAXINSTRUCTION][MAXINSTRUCTION] = {
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr },
	{ op_addr, op_addi, op_mulr, op_muli, op_banr, op_bani, op_bori, op_borr, op_setr, op_seti, op_gtir, op_gtri, op_gtrr, op_eqir, op_eqri, op_eqrr }
};

int prog_size = 0;
struct instruction instructions[PROG_MAX];

#define EXITCODE_END	1
#define EXITCODE_RUNNING	0

int run(struct machine* machine)
{
	int found = 0;
	if (machine->ip >= 0 && machine->ip < prog_size) {
		// Off course we can optimze this away by making the code jumptable filled correctly, but this should work as well
		for (int inst = 0 ; inst < MAXINSTRUCTION; inst++) {
			if (operationsmap[instructions[machine->ip].code][inst]) {
				int result = operationsmap[instructions[machine->ip].code][inst](machine, &instructions[machine->ip]);
				if (!result) {
					printf("Operation failed during run\n");
					exit(1);
				}
				found++;
			}
		}
		if (found != 1) {
			printf ("Cannot find instruction for instruction code %d (%d)\n", instructions[machine->ip].code, found);
			exit (1);
		}
		machine->ip++;
		return EXITCODE_RUNNING;
	}
	else 
		return EXITCODE_END;
}

void loadprogram()
{
	char line[1000];
	while (fgets(line, sizeof line, stdin)!= NULL) {
		struct instruction new;
		if (sscanf(line, "%d%ld%ld%ld", &new.code, &new.param1, &new.param2, &new.param3) == 4) {
			if (prog_size >= PROG_MAX)  {
				printf ("Program too large\n");	
				exit(1);
			}
			if (new.code < 0 || new.code > 15) {
				printf ("Program opcode not in range\n");
				exit(1);
			}
			instructions[prog_size++] = new;
		}
	}
	
}

void loadtests()
{
	char line[1000];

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
		if (instruction.code < 0 || instruction.code > 15)
			exit(0);

		for (int oper = 0; oper < MAXINSTRUCTION; oper++) {
			// The opcode has failed before for this operation, no need to test again
			if (!operationsmap[instruction.code][oper]) continue;

			struct machine init = before;
			int success = operationsmap[instruction.code][oper](&init, &instruction);

			// Compare register values, only when succesfull operation
			if (success) {
				for (int j = 0; j < MAXREGISTER ; j++)
					if (init.registers[j] != after.registers[j])
						success = 0;
			}

			// Clean from the operations map when failed
			if (!success)
				operationsmap[instruction.code][oper] = NULL;
				
		}
	}
}

void sweepoperationsmap()
{
	int cleared;
	do {
		cleared  = 0;
		for (int opcode = 0 ; opcode < MAXINSTRUCTION; opcode++)
		{
			// Count the number of real operations mapped to this code
			int baseopcount = 0;

			// List is the last operation found in the list
			int foundposop = 0;
			for (int posop = 0 ; posop < MAXINSTRUCTION; posop++) {
				if (operationsmap[opcode][posop] != NULL) {
					baseopcount ++;
					foundposop = posop;
				}
			}
			if (baseopcount == 1) {
				// This instruction has only 1 possible operation, therefore clear this operation on other opcodes
				for (int otherop = 0; otherop < MAXINSTRUCTION; otherop++) {
					if (otherop == opcode) continue; // skip current operation from clearing
					if (operationsmap[otherop][foundposop]) {
						operationsmap[otherop][foundposop] =  NULL;

						// Only set the cleared flag when a real clear took place
						cleared = 1;
					}
				}
			}
		}
	} while (cleared);
	for (int opcode = 0 ; opcode < MAXINSTRUCTION; opcode++)
	{
		// Count the number of real operations mapped to this code
		int baseopcount = 0;
		for (int posop = 0 ; posop < MAXINSTRUCTION; posop++)
			baseopcount += operationsmap[opcode][posop] != NULL;
		if (baseopcount != 1) {
			printf ("Opcode maps to more than one operation\n");		
			exit(1);
		}
	}
			
}

int main ()
{
	loadtests();

	sweepoperationsmap();


	loadprogram();

	struct machine machine1;
	memset(&machine1, 0, sizeof machine1);

	while (run(&machine1) == EXITCODE_RUNNING)
		;
	printf ("reg [0] = %ld\n", machine1.registers[0]);


	return 0;
}
