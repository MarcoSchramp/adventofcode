
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct reg {
	char *name;
	long value;
	struct reg* next;
} *reglist;

struct reg* get_reg(char *name)
{
	struct reg* reg = reglist;
	while(reg) {
		if (strcmp(reg->name, name) == 0)
			return reg;
		reg = reg->next;
	}
	reg = malloc(sizeof *reg);
	reg->name = strdup(name);
	reg->value = 0;

	reg->next = reglist;
	reglist = reg;
	return reg;
}

int main()
{
	char line[200];	
	long heighestvalue = 0;
	while (fgets(line, sizeof line, stdin) != NULL) {
		char *reg1	= strtok(line, " \n");
		char *op	= strtok(NULL, " \n");
		char *v1	= strtok(NULL, " \n");
		/* skip if */	  strtok(NULL, " \n");
		char *reg2	= strtok(NULL, " \n");
		char *comp	= strtok(NULL, " \n");
		char *v2	= strtok(NULL, " \n");
		struct reg* reg2_reg = get_reg(reg2);
		long value2	= atol(v2);
		int exec;
		if (strcmp(comp, "<") == 0)  exec = reg2_reg->value < value2;
		if (strcmp(comp, "<=") == 0) exec = reg2_reg->value <= value2;
		if (strcmp(comp, "==") == 0) exec = reg2_reg->value == value2;
		if (strcmp(comp, ">") == 0)  exec = reg2_reg->value > value2;
		if (strcmp(comp, ">=") == 0) exec = reg2_reg->value >= value2;
		if (strcmp(comp, "!=") == 0) exec = reg2_reg->value != value2;
		if (exec) {
			struct reg* reg1_reg = get_reg(reg1);
			long value1 = atol(v1);
			if (strcmp(op, "inc") == 0)  reg1_reg->value += value1;
			if (strcmp(op, "dec") == 0)  reg1_reg->value -= value1;
			if (reg1_reg->value > heighestvalue)
				heighestvalue = reg1_reg->value;
		}
	}

	struct reg* largest = reglist;
	for (struct reg* reg = reglist; reg; reg=reg->next) 
		if (reg->value > largest->value)
			largest = reg;

	printf ("Largest reg %s has value %ld", largest->name, largest->value);
	
	printf ("Heighest value encounterd in process: %ld\n", heighestvalue);
	while(reglist) {
		struct reg* reg = reglist;
		reglist = reg->next;	
		free(reg->name);
		free(reg);
	}

	return 0;
}
