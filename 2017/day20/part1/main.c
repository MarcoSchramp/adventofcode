
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct v3 {
	int x;
	int y;
	int z;
};

struct particle {
	int particleno;
	//struct v3 pos;
	//struct v3 speed;
	struct v3 acc;
};

struct particlelist {
	struct particle particle;
	struct particlelist *next;
};

int main(int argc, char *argv[])
{

	struct particlelist* list =  NULL;
	char line[1000];
	int count = 0;
	while (fgets(line, sizeof line, stdin) != NULL) {
		struct particlelist* new = malloc(sizeof *new);
		new->next = list;
		list = new;
		new->particle.particleno = count++;

		char *token = strtok(line, "pav<>,= ");
		      token = strtok(NULL, "pav<>,= ");
		      token = strtok(NULL, "pav<>,= ");
		      token = strtok(NULL, "pav<>,= ");
		      token = strtok(NULL, "pav<>,= ");
		      token = strtok(NULL, "pav<>,= ");
		      token = strtok(NULL, "pav<>,= "); new->particle.acc.x = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.acc.y = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.acc.z = atoi(token);
	}
	int minacc = 100000000;
	int foundindex = -1;

	for (struct particlelist* l = list; l; l = l->next) {
		int acc = abs(l->particle.acc.x) + abs(l->particle.acc.y) + abs(l->particle.acc.z);
		if (acc < minacc) {
			minacc = acc;
			foundindex = l->particle.particleno;
		}
	}

	printf ("particleno = %d\n", foundindex);

	
	return 0;
}
