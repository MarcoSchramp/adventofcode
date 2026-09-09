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

struct intersectionpoint {
	int t;
	int isvalid;
};

struct intersectresult {
	struct intersectionpoint t1;
	struct intersectionpoint t2;
};

struct intersectresult intersect(int p1, int v1, int a1, int p2, int v2, int a2)
{
	// p1 + t * v1 + t* (t-1) * a1 = p2 + t * v2 + t * (t -1) * a2
	// p1 - p2 + t * (v1 - v2) + 0.5 * t* (t+1) * (a1  - a2) = 0
	// p1 - p2 + t * (v1 - v2 + 0.5*(a1 - a2)) + 0.5 * t * t * (a1  - a2) = 0
	// dp + t * (dv + 0.5 da) + 0.5 * t * t * (da) = 0
	// 2* dp + t * (2* dv + da) + t * t * (da) = 0

	// t = (-b +- sqrt(b*b - 4 * a * c)) / (2 * a * c)
	// t = (-(dv -da) +- sqrt((dv - da) * (dv - da) - 4 * da * dp)) / (2 * da * dp)	
	// D = (dv - da) * (dv - da) - 4 * da * dp)


	printf ("Intersecting: %d + %d*t + %d*t*t = %d + %d*t + %d*t*t\n", p1, v1, a1, p2, v2, a2);
	int da = a1-a2;
	int dv = v1-v2;
	int dp = p1-p2;

	int A = da;
	int B = 2*dv-da;
	int C = 2*dp;
	if (A == 0) {
		// linear equation!!!
		result.t2.isvalid = 0;
		if (B == 0) {
			// complete parallel
			result.t1.isvalid = 2;
			result.t1.t = C == 0; // When C == 0, then trajectory is identical!
		}
		else {	
			if (C % B == 0) {
				result.t1 = C / B;
				result.t1.isvalid = 1;
			}
			else {
				// Intersection at fractional time --> No valid intersection
				result.t1.isvalid = 0;
			}
		}
		return result;
	}

	int D =  B * B  - 4 * A * C;
	struct intersectresult result;
	if (D < 0) {
		result.t1.isvalid = 0;
		result.t2.isvalid = 0;
		printf ("no intersection D(%d) < 0\n", D);
		return result;
	}
	int sqrtd = (int) round(sqrt((double) D));
	if (sqrtd*sqrtd - D != 0) {
		// Root is not a whole number
		printf ("no intersection sqrtd*sqtrd(%d) - D (%d) != 0\n", sqrtd, D);
		result.t1.isvalid = 0;
		result.t2.isvalid = 0;
		return result;
	}

	if (A*C == 0) {
		printf ("no intersection A*C (%d*%d) != 0\n", A, C);
		result.t1.isvalid = 0;
		result.t2.isvalid = 0;
		return result;
	}


	if ((- B - sqrtd) % (2 * A * C)  ) {
		printf ("no intersection (-B(%d) - sqrd(%d)) %% (2A(%d)C(%d)) != 0\n", B, sqrtd, A, C);
		result.t1.isvalid = 0;
	}
	else {
		result.t1.isvalid = 1;
		result.t1.t = (- B - sqrtd) / (- 2 * A * C);
		printf ("Found: intersection 1 %d\n", result.t1.t);
	}

	if ((- B + sqrtd) % (2 * A * C) ) {
		printf ("no intersection (-B(%d) + sqrd(%d)) %% (2A(%d)C(%d)) != 0\n", B, sqrtd, A, C);
		result.t2.isvalid = 0;
	}
	else {
		result.t2.isvalid = 1;
		result.t2.t = (- B + sqrtd) / (- 2 * A * C);
		printf ("Found: intersection 2 %d\n", result.t2.t);
	}
	return result;
}

int isequal(struct intersectionpoint* p1, struct intersectionpoint* p2)
{
	if (!p1->isvalid) return 0;
	if (!p2->isvalid) return 0;
	if (p1->t < 0) return 0; // no collisions in the past
	if (p2->t < 0) return 0;
	return p1->t == p2->t;
}

int collide(struct particle* p1, struct particle* p2)
{
	struct intersectresult x = intersect(p1->pos.x, p1->speed.x, p1->acc.x, p2->pos.x, p2->speed.x, p2->acc.x);
	struct intersectresult y = intersect(p1->pos.y, p1->speed.y, p1->acc.y, p2->pos.y, p2->speed.x, p2->acc.y);
	struct intersectresult z = intersect(p1->pos.z, p1->speed.z, p1->acc.z, p2->pos.z, p2->speed.z, p2->acc.z);

	printf ("x: (1) %d (valid %d) (2) %d (valid %d)\n", x.t1.t, x.t1.isvalid, x.t2.t, x.t2.isvalid);
	printf ("y: (1) %d (valid %d) (2) %d (valid %d)\n", y.t1.t, y.t1.isvalid, y.t2.t, y.t2.isvalid);
	printf ("z: (1) %d (valid %d) (2) %d (valid %d)\n", z.t1.t, z.t1.isvalid, z.t2.t, z.t2.isvalid);

	if (isequal(&x.t1, &y.t1)) {
		if (isequal(&y.t1, &z.t1) || isequal(&y.t1, &z.t2)) {
			return 1;
		}
	}
	if (isequal(&x.t1, &y.t2)) {
		if (isequal(&y.t2, &z.t1) || isequal(&y.t2, &z.t2)) {
			return 1;
		}
	}
	if (isequal(&x.t2, &y.t1)) {
		if (isequal(&y.t1, &z.t1) || isequal(&y.t1,& z.t2)) {
			return 1;
		}
	}
	if (isequal(&x.t2, &y.t2)) {
		if (isequal(&y.t2, &z.t1) || isequal(&y.t2, &z.t2)) {
			return 1;
		}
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
			if (collide(&l->particle, &l2->particle)) {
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
