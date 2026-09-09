#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

struct v3 {
	int x;
	int y;
	int z;
};

struct particle {
	int particleno;
	int collision;
	struct v3 pos;
	struct v3 speed;
	struct v3 acc;
};

struct particlelist {
	struct particle particle;
	struct particlelist *next;
};


int isequal(struct particle* p1, struct particle* p2)
{	
	// Then what is a better stop criterium than 40?
	// Initial answer found at 1000
	for (int t = 0; t < 40; t++)
	{
		struct v3 s1 = {
			p1->pos.x + p1->speed.x  * t + p1->acc.x * t * (t + 1) / 2,
			p1->pos.y + p1->speed.y  * t + p1->acc.y * t * (t + 1) / 2,
			p1->pos.z + p1->speed.z  * t + p1->acc.z * t * (t + 1) / 2
		};
		struct v3 s2 = {
			p2->pos.x + p2->speed.x  * t + p2->acc.x * t * (t + 1) / 2,
			p2->pos.y + p2->speed.y  * t + p2->acc.y * t * (t + 1) / 2,
			p2->pos.z + p2->speed.z  * t + p2->acc.z * t * (t + 1) / 2
		};
		if (s1.x == s2.x && s1.y == s2.y && s1.z == s2.z)
			return 1;
	}
	return 0;
}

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
		new->particle.collision = 0;

		char *token = strtok(line, "pav<>,= "); new->particle.pos.x = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.pos.y = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.pos.z = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.speed.x = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.speed.y = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.speed.z = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.acc.x = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.acc.y = atoi(token);
		      token = strtok(NULL, "pav<>,= "); new->particle.acc.z = atoi(token);
	}

	// Now do something with the collide functions and remove from list (or mark down as collision)
	int remainingcount = 0;
	for (struct particlelist* l = list; l; l = l->next) {
		for (struct particlelist* l2 = l->next; l2; l2 = l2->next) {
			if (isequal(&l->particle, &l2->particle)) {
				l->particle.collision = 1;
				l2->particle.collision = 1;
			}
		}
		if (!l->particle.collision)
			remainingcount++;
	}

	printf ("remaining = %d\n", remainingcount);

	
	return 0;
}
