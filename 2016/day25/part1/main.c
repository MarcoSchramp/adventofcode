#include<stdlib.h>
#include<stdio.h>
#include<string.h>


#define REG_DIRECT	0
#define REG_A	1
#define REG_B	2
#define REG_C	3
#define REG_D	4

#define CMD_CPY	1
#define CMD_INC	2
#define CMD_DEC	3
#define CMD_JNZ	4
#define CMD_TGL	5
#define CMD_OUT	6

struct command {
	char *line;
	int cmd;
	long value_source;
	int reg_source;
	long value_target;
	int reg_target;
	int toggled;
};

struct CPU {	
	int ip;
	long a;
	long b;
	long c;
	long d;
};

struct command program[100];
int  end = 0;
int signal;
int signalfirst;
int signalwrong;
int signalcount;

void cmd_cpy(struct command* cmd, struct CPU* CPU)
{
	long value;
	switch (cmd->reg_source) {
		case REG_DIRECT: value = cmd->value_source; break;
		case REG_A: value = CPU->a; break;
		case REG_B: value = CPU->b; break;
		case REG_C: value = CPU->c; break;
		case REG_D: value = CPU->d; break;
	}
	switch (cmd->reg_target) {
		case REG_DIRECT: break; // Ignore command, cannot assign to constant
		case REG_A: CPU->a = value; break;
		case REG_B: CPU->b = value; break;
		case REG_C: CPU->c = value; break;
		case REG_D: CPU->d = value; break;
	}
	CPU->ip++;
}
void cmd_inc(struct command* cmd, struct CPU* CPU)
{
	switch (cmd->reg_target) {
		case REG_DIRECT: break; // Ignore command, cannot assign to constant
		case REG_A: CPU->a++; break;
		case REG_B: CPU->b++; break;
		case REG_C: CPU->c++; break;
		case REG_D: CPU->d++; break;
	}
	CPU->ip++;
}

void cmd_dec(struct command* cmd, struct CPU* CPU)
{
	switch (cmd->reg_target) {
		case REG_DIRECT: break; // Ignore command, cannot assign to constant
		case REG_A: CPU->a--; break;
		case REG_B: CPU->b--; break;
		case REG_C: CPU->c--; break;
		case REG_D: CPU->d--; break;
	}
	CPU->ip++;
}

void cmd_out(struct command* cmd, struct CPU* CPU)
{
	long value;
	switch (cmd->reg_source) {
		case REG_DIRECT: value = cmd->value_source; break;
		case REG_A: value = CPU->a; break;
		case REG_B: value = CPU->b; break;
		case REG_C: value = CPU->c; break;
		case REG_D: value = CPU->d; break;
	}
	if (!signalfirst) {
		if (signal != !value)
			signalwrong = 1;
	}
	signalfirst = 0;
	signalcount ++;
	signal = value;
	printf("%d", signal);
	CPU->ip++;
}

void cmd_jnz(struct command* cmd, struct CPU* CPU)
{
	long value;
	long distance;
	switch (cmd->reg_source) {
		case REG_DIRECT: value = cmd->value_source; break;
		case REG_A: value = CPU->a; break;
		case REG_B: value = CPU->b; break;
		case REG_C: value = CPU->c; break;
		case REG_D: value = CPU->d; break;
	}
	switch (cmd->reg_target) {
		case REG_DIRECT: distance = cmd->value_target; break;
		case REG_A: distance = CPU->a; break;
		case REG_B: distance = CPU->b; break;
		case REG_C: distance = CPU->c; break;
		case REG_D: distance = CPU->d; break;
	}
	if (value && CPU->ip + distance >= 0)
		CPU->ip += distance;
	else
		CPU->ip++;
}
void cmd_tgl(struct command* cmd, struct CPU* CPU)
{
	long distance;
	switch (cmd->reg_target) {
		case REG_DIRECT: distance = cmd->value_target; break;
		case REG_A: distance = CPU->a; break;
		case REG_B: distance = CPU->b; break;
		case REG_C: distance = CPU->c; break;
		case REG_D: distance = CPU->d; break;
	}
	// Must be in program range
	if (CPU->ip + distance >= 0 && CPU->ip + distance < end)
		program[CPU->ip + distance].toggled = !program[CPU->ip + distance].toggled;
	CPU->ip++;
}

int run(long a)
{
	struct CPU CPU;
	CPU.ip = 0;
	signalwrong = 0;
	signalcount = 0;
	signalfirst = 1;

	CPU.a = a;
	CPU.b = 0;
	CPU.c = 0;
	CPU.d = 0;
	

	while (!signalwrong && CPU.ip != end && signalcount < 10000) {
		struct command *cmd = program + CPU.ip;
//		printf ("(%d %d %d %d %d) --> ", CPU.ip, CPU.a, CPU.b, CPU.c, CPU.d);
		switch (cmd->cmd) {
		case CMD_CPY:
			if (!cmd->toggled)
				cmd_cpy(cmd, &CPU);
			else
				cmd_jnz(cmd, &CPU);
			break;
		case CMD_INC:
			if (!cmd->toggled)
				cmd_inc(cmd, &CPU);
			else
				cmd_dec(cmd, &CPU);
			break;
		case CMD_DEC:
			if (!cmd->toggled)
				cmd_dec(cmd, &CPU);
			else
				cmd_inc(cmd, &CPU);
			break;
		case CMD_OUT:
			cmd_out(cmd, &CPU);
			break;
		case CMD_TGL:
			if (!cmd->toggled)
				cmd_tgl(cmd, &CPU);
			else
				cmd_inc(cmd, &CPU);
			break;
		case CMD_JNZ:
			if (!cmd->toggled)
				cmd_jnz(cmd, &CPU);
			else
				cmd_cpy(cmd, &CPU);
			break;
		}
		//printf ("(ip=%3d a=%3ld b=%3ld c=%3ld d=%3ld, tgl=%d) %s", CPU.ip, CPU.a, CPU.b, CPU.c, CPU.d, cmd->toggled, cmd->line);
	}
	if (!signalwrong) {
		printf ("a = %ld\n", a);
	}
	else 
		printf ("No success a = %ld (%d)\n", a, signalcount);
	return signalwrong;
}

void set_argument(char *arg, int* reg, long* value)
{
	static char registers[] = "abcd";
	char *foundreg = strchr(registers, *arg);
	if (foundreg) {
		*reg = foundreg - registers + 1;
	}
	else {
		*reg = REG_DIRECT;
		*value = atoi(arg);
	}
}

void load()
{
	char line[100];
	while (fgets(line, sizeof line, stdin) != NULL) {
		struct command cmd;
		cmd.line = strdup(line);

		char* cmdtext = strtok(line, " \n");
		if (!strcmp(cmdtext, "cpy")) {
			char *in = strtok(NULL, " \n");
			char *out = strtok(NULL, " \n");
			cmd.cmd =  CMD_CPY;
			set_argument(in, &cmd.reg_source, &cmd.value_source);
			set_argument(out, &cmd.reg_target, &cmd.value_target);
		}
		else if (!strcmp(cmdtext, "out")) {
			char *out = strtok(NULL, " \n");
			cmd.cmd =  CMD_OUT;
			set_argument(out, &cmd.reg_source, &cmd.value_source);
		}
		else if (!strcmp(cmdtext, "inc")) {
			char *out = strtok(NULL, " \n");
			cmd.cmd =  CMD_INC;
			set_argument(out, &cmd.reg_target, &cmd.value_target);
		}
		else if (!strcmp(cmdtext, "dec")) {
			char *out = strtok(NULL, " \n");
			cmd.cmd =  CMD_DEC;
			set_argument(out, &cmd.reg_target, &cmd.value_target);
		}
		else if (!strcmp(cmdtext, "jnz")) {
			char *in = strtok(NULL, " \n");
			char *out = strtok(NULL, " \n");
			cmd.cmd =  CMD_JNZ;
			set_argument(in, &cmd.reg_source, &cmd.value_source);
			set_argument(out, &cmd.reg_target, &cmd.value_target);
		}
		else if (!strcmp(cmdtext, "tgl")) {
			char *out = strtok(NULL, " \n");
			cmd.cmd =  CMD_TGL;
			set_argument(out, &cmd.reg_target, &cmd.value_target);
		}
		cmd.toggled = 0;
		program[end++] = cmd;
	}
}

int main(int argc, char* argv[])
{
	load();	
	long i = 0;
	while (run(i++));

	return 0;
}
