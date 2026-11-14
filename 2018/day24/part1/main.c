#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXUNITS 100

#define ARMY_IMMUNE	1
#define ARMY_INFECTION  2

struct attacktype {
	char* name;
	int bitmask;
};

struct attacktype attacktypes[] = {
	{ "bludgeoning",	0x01 },
	{ "fire",		0x02 },
	{ "slashing",		0x04 },
	{ "cold",		0x08 },
	{ "radiation",		0x10 }
};

#define ATTACKTYPE_COUNT (sizeof attacktypes / sizeof *attacktypes)

struct group {
	// These properties are initialized from input
	int army;	// Indicates the army that the groups belongs to
	int unitcount;	// Number of units in the group, decreases during simulation
	int hitpoints;	// Number of hitpoints each unit can accept
	int weakness;	// Bitmask --> which weakness (see attacktypes for bits)
	int immunity;	// Bitmask --> which immunity (see attacktypes for bits)
	int damage;	// Attack power of each unit
	int attack;	// bitmask --> Which damage it deals (only 1 bit set!) (see attacktypes for bits)
	int initiative; // Order of initiative

	struct group* target; // Filled during selection phase, used during attack phase
	int underattack; // Filled during selection phase, used during attack phase
};

// Array with all the groups and their properies (in reading order)
#define GROUPS_MAX 50
struct group groups[GROUPS_MAX];
int group_count = 0;

int effectivepower(struct group* group)
{
	return group->unitcount * group->damage;
}

void printgroup(struct group* group)
{
	printf ("Army            : %d\n", group->army);
	printf ("Units           : %d\n", group->unitcount);
	printf ("Hitpoints       : %d\n", group->hitpoints);
	printf ("Damage          : %d\n", group->damage);
	printf ("Initiative      : %d\n", group->initiative);
	printf ("Effective power : %d\n", effectivepower(group));
	printf ("Weakness        :");
	for (int i = 0; i < ATTACKTYPE_COUNT; i++)
		if (group->weakness & attacktypes[i].bitmask) printf(" %s", attacktypes[i].name);
	printf ("\n");
	printf ("Immunity        :");
	for (int i = 0; i < ATTACKTYPE_COUNT; i++)
		if (group->immunity & attacktypes[i].bitmask) printf(" %s", attacktypes[i].name);
	printf ("\n");
	printf ("Attack          :");
	for (int i = 0; i < ATTACKTYPE_COUNT; i++)
		if (group->attack & attacktypes[i].bitmask) printf(" %s", attacktypes[i].name);
	printf ("\n");
	printf ("---------------------------------\n");
}


// sort in decreasing order by effective power
int effectivepower_cmp(const void* l , const void* r)
{
	struct group **left = (struct group**) l;
	struct group **right = (struct group**) r;
	
	if (effectivepower(*left) < effectivepower(*right)) return 1;
	if (effectivepower(*left) > effectivepower(*right)) return -1;
	return 0;
}

// sort  in decreasing order of initiative
int initiative_cmp(const void* l , const void* r)
{
	struct group **left = (struct group**) l;
	struct group **right = (struct group**) r;
	
	if ((*left)->initiative < (*right)->initiative) return 1;
	if ((*left)->initiative > (*right)->initiative) return -1;
	return 0;
}


// must return 0 if right is sorted before left, 1 otherwise
struct group* findattackgroup(struct group* attacker)
{
	struct group* result = NULL;
	int bestdamagedealt = 0;

	// Empty group cannot attack
	if (attacker->unitcount == 0) {
		return NULL;
	}

	for (int i = 0; i < group_count; i++) {
		if (groups + i ==  attacker) continue; // skip attacker in list
		if (groups[i].army == attacker->army) continue; // Skip same army
		if (groups[i].underattack) continue; // Skip groups that will be under attack by other groups
		if (groups[i].unitcount == 0) continue; // Skip groups that are not in combat

		// Calculate damage dealt, based on immunity and weakness
		int damagedealt = attacker->damage;
		if (groups[i].immunity & attacker->attack)
			damagedealt = 0;
		if (groups[i].weakness & attacker->attack)
			damagedealt += damagedealt;

		if (damagedealt == 0) continue; // No damage dealt --> skip

		// Rule for prioritizing the selection of the target
		int found = 0;
		/* First appropriate match found */
		if ( result == NULL) found  = 1;

		/*     Best damage dealt */
		else if (damagedealt > bestdamagedealt)  found = 1;

		/* best effective power,due to previous evaluation --> result != NULL */
		else if (damagedealt == bestdamagedealt && effectivepower(groups+i) > effectivepower (result)) found = 1;

		/* Highest initiative */
		else if (damagedealt == bestdamagedealt && effectivepower(groups+i) == effectivepower (result) && groups[i].initiative > result->initiative) found = 1;
			
		if (found) {
			bestdamagedealt = damagedealt;
			result = groups + i;
		}
	}
	return result;
}


// Parse modes --> know what to expect
#define MODE_UNITS	1
#define MODE_HITPOINTS	2
#define MODE_INITIATIVE	3
#define MODE_IMMUNE	4
#define MODE_WEAK	5
#define MODE_ATTACK	6
#define MODE_DONE	7

// Simple parser: it triggers on some keywords and ignores anything else
int parse(char* line, struct group* group, int* army)
{
	// parser initiatial mode
	int mode = MODE_UNITS;

	struct group new;
	memset (&new, 0, sizeof new);
	group->army = *army;
	group->target = NULL; // Just initialize, not relevant now
	group->underattack = 0; // Just initialize, not relevant now

	for (char * token = strtok(line, " ,);:(\n\r"); token; token =strtok(NULL, " ,);:(\n\r")) {
		if (strspn(token, "0123456789") == strlen(token)) {
			// Decimal!
			int v = atoi(token);
			switch (mode) {
			case MODE_UNITS:
				group->unitcount = v;
				break;
			case MODE_HITPOINTS:
				group->hitpoints = v;
				break;
			case MODE_INITIATIVE:
				group->initiative = v;
				mode = MODE_DONE;
				break;
			case MODE_ATTACK:
				group->damage = v;
				break;
			case MODE_IMMUNE:
			case MODE_WEAK:
			case MODE_DONE:
				fprintf (stderr, "Parse error, unexpected number\n");
				exit (EXIT_FAILURE);
				break;
			}
		}
		else if (!strcmp(token, "Infection")) {
			*army = ARMY_INFECTION;
			mode = MODE_DONE;
		}
		else if (!strcmp(token, "Immune")) { // note the capitals
			*army = ARMY_IMMUNE;
			mode = MODE_DONE;
		}
		else if (!strcmp(token, "units"))
			mode = MODE_HITPOINTS;
		else if (!strcmp(token, "immune")) // Not the absense of capitals
			mode = MODE_IMMUNE;
		else if (!strcmp(token, "weak"))
			mode = MODE_WEAK;
		else if (!strcmp(token, "attack"))
			mode = MODE_ATTACK;
		else if (!strcmp(token, "initiative"))
			mode = MODE_INITIATIVE;
		else {
			for (int i = 0 ; i < ATTACKTYPE_COUNT; i++)
				if (!strcmp(attacktypes[i].name, token)) {
					switch (mode) {
					case MODE_UNITS:
					case MODE_HITPOINTS:
					case MODE_INITIATIVE:
					case MODE_DONE:
						fprintf (stderr, "Parse error, unexpected attack type (mode = %d)\n", mode);
						exit (EXIT_FAILURE);
						break;
					case MODE_ATTACK:
						if (group->attack) {
							fprintf (stderr, "Parse error, unexpected attack type when attack type has been set\n");
							exit (EXIT_FAILURE);
						}
						group->attack |= attacktypes[i].bitmask;
						break;
					case MODE_IMMUNE:
						group->immunity |= attacktypes[i].bitmask;
						break;
					case MODE_WEAK:
						group->weakness |= attacktypes[i].bitmask;
						break;
					}
				}
			// ignore words that aren't recognized!
		}
		
	}
	return mode == MODE_DONE;
}

int main(void)
{
	// Should be enough
	char line[1000];
	
	// Arrays of pointers used to hold the two sorted lists
	struct group* effectivepower_sorted[MAXUNITS];
	struct group* initiative_sorted[MAXUNITS];

	int army = ARMY_IMMUNE;
	while (fgets(line, sizeof line, stdin) != NULL) {
		if (group_count >= GROUPS_MAX) {
			fprintf (stderr, "Too many groups!\n");
			return EXIT_FAILURE;
		}
		if (parse(line, groups + group_count , &army)) {
			// Fill the lists that must be sorted later for the
			// ordered processing of selection and attack
			effectivepower_sorted[group_count] = groups + group_count;
			initiative_sorted[group_count] = groups + group_count;
			group_count++;
		}
	}


	// Sort by descending order of initiative
	qsort (initiative_sorted, group_count, sizeof *initiative_sorted, initiative_cmp);

	int infectioncount = 0;
	int immunecount = 0;
	do {
		// Clear under-attack target
		for (int i = 0; i < group_count; i++) {
			groups[i].underattack = 0;
			groups[i].target = NULL;
		}

		// Resort effective power each round (effective power changes after each round)
		qsort (effectivepower_sorted, group_count, sizeof *effectivepower_sorted, effectivepower_cmp);

		// Selection round, in order of effective power
		for (int i = 0; i < group_count; i++) {

			struct group* attacker = effectivepower_sorted[i];
			struct group* target = findattackgroup(attacker);
			attacker->target = target;
			if (target) {
				target->underattack  = 1;
			}
		}

		// attack round in order of initiative
		for (int i = 0; i < group_count; i++) {
			// Unit count must also be tested here, because it can decrease during attack
			struct group *attacker = initiative_sorted[i];
			if (attacker->target && attacker->unitcount != 0) {
				struct group* target = attacker->target;
		
				if (target) {
					int ep = effectivepower(attacker); // groups[i].effectivepower;
					if (attacker->attack & target->weakness)
						ep = ep + ep;

					// Theorerical not possible, because in selection round this is ruled out
					if (attacker->attack & target->immunity)
						ep = 0;

					int kills = ep / target->hitpoints;

					target->unitcount = target->unitcount - kills;

					if (target->unitcount < 0)
						target->unitcount = 0;
				}
			}
		}

		// Check for winner
		infectioncount = 0;
		immunecount = 0;
		for (int i = 0; i < group_count; i++) {	
			if (groups[i].army == ARMY_IMMUNE) immunecount += groups[i].unitcount;
			else if (groups[i].army == ARMY_INFECTION) infectioncount += groups[i].unitcount;
			else {
				fprintf (stderr, "Internal error\n");
				return EXIT_FAILURE;
			}
		}
	} while (immunecount != 0 && infectioncount);

	printf ("Remaining :immune %d infection %d\n", immunecount, infectioncount);
	
	return 0;
}
