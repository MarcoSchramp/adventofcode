#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// Array with all the groups and their properties (in reading order)
#define GROUPS_MAX 50
int effectivepower(struct group* group)
{
	return group->unitcount * group->damage;
}

// sort in decreasing order by effective power
int effectivepower_cmp(const void* l , const void* r)
{
	struct group **left = (struct group**) l;
	struct group **right = (struct group**) r;
	
	if (effectivepower(*left) < effectivepower(*right)) return 1;
	if (effectivepower(*left) > effectivepower(*right)) return -1;

	// In case of tie
	if ((*left)->initiative < (*right)->initiative) return 1;
	if ((*left)->initiative > (*right)->initiative) return -1;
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


// Returns an appropriate attack group, according to preference rules
// Returns NULL when no attack group can be found
struct group* findattackgroup(struct group* attacker, struct group* groups, int group_count)
{
	struct group* result = NULL;
	int bestdamagedealt = 0;

	// Empty group cannot attack
	if (attacker->unitcount == 0) {
		return NULL;
	}

	// Check all groups
	for (int i = 0; i < group_count; i++) {
	
		// First some simple sanity checks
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
		if (result == NULL) found  = 1;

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


// Parse states --> know what to expect
#define STATE_UNITS	1
#define STATE_HITPOINTS	2
#define STATE_INITIATIVE	3
#define STATE_IMMUNE	4
#define STATE_WEAK	5
#define STATE_ATTACK	6
#define STATE_DONE	7
#define STATE_DONEARMY	8

// Simple parser: it triggers on some keywords and ignores anything else
int parse(char* line, struct group* group, int* army)
{
	// parser initial state
	int state = STATE_UNITS;

	struct group newgroup;
	memset (&newgroup, 0, sizeof newgroup);
	newgroup.army = *army;

	for (char * token = strtok(line, " ,);:(\n\r"); token; token =strtok(NULL, " ,);:(\n\r")) {
		if (strspn(token, "0123456789") == strlen(token)) {
			// Decimal!
			int v = atoi(token);
			switch (state) {
			case STATE_UNITS:
				newgroup.unitcount = v;
				break;
			case STATE_HITPOINTS:
				newgroup.hitpoints = v;
				break;
			case STATE_INITIATIVE:
				newgroup.initiative = v;
				state = STATE_DONE;
				break;
			case STATE_ATTACK:
				newgroup.damage = v;
				break;
			case STATE_IMMUNE:
			case STATE_WEAK:
			case STATE_DONE:
			case STATE_DONEARMY:
				fprintf (stderr, "Parse error, unexpected number\n");
				exit (EXIT_FAILURE);
				break;
			}
		}
		else if (!strcmp(token, "Infection")) {
			*army = ARMY_INFECTION;
			state = STATE_DONEARMY;
		}
		else if (!strcmp(token, "Immune")) { // note the capitals
			*army = ARMY_IMMUNE;
			state = STATE_DONEARMY;
		}
		else if (!strcmp(token, "units"))
			state = STATE_HITPOINTS;
		else if (!strcmp(token, "immune")) // Note the absence of capitals
			state = STATE_IMMUNE;
		else if (!strcmp(token, "weak"))
			state = STATE_WEAK;
		else if (!strcmp(token, "attack"))
			state = STATE_ATTACK;
		else if (!strcmp(token, "initiative")) {
			if (!newgroup.attack) {
				fprintf(stderr, "No attack found in input before keyword \"initiative\"\n");
				exit(EXIT_FAILURE);
			}
			state = STATE_INITIATIVE;
		}
		else {
			for (size_t i = 0 ; i < ATTACKTYPE_COUNT; i++)
				if (!strcmp(attacktypes[i].name, token)) {
					switch (state) {
					case STATE_UNITS:
					case STATE_HITPOINTS:
					case STATE_INITIATIVE:
					case STATE_DONE:
					case STATE_DONEARMY:
						fprintf (stderr, "Parse error, unexpected attack type (state = %d)\n", state);
						exit (EXIT_FAILURE);
						break;
					case STATE_ATTACK:
						if (newgroup.attack) {
							fprintf (stderr, "Parse error, unexpected attack type when attack type has been set\n");
							exit (EXIT_FAILURE);
						}
						newgroup.attack |= attacktypes[i].bitmask;
						break;
					case STATE_IMMUNE:
						newgroup.immunity |= attacktypes[i].bitmask;
						break;
					case STATE_WEAK:
						newgroup.weakness |= attacktypes[i].bitmask;
						break;
					}
				}
			// ignore words that aren't recognized!
		}
		
	}
	if (state == STATE_DONE)
		*group = newgroup;
	return state == STATE_DONE;
}

int play(struct group* groups, int group_count)
{
	// Arrays of pointers used to hold the two sorted lists
	struct group* effectivepower_sorted[GROUPS_MAX];
	struct group* initiative_sorted[GROUPS_MAX];
	for (int i = 0 ;i < group_count; i++) {
		effectivepower_sorted[i] = groups + i;
		initiative_sorted[i] = groups + i;
	}

	// Sort by descending order of initiative
	qsort (initiative_sorted, group_count, sizeof *initiative_sorted, initiative_cmp);

	// Here the simulation starts
	int previnfectioncount = 0;
	int previmmunecount = 0;
	int infectioncount = 0;
	int immunecount = 0;
	do {
		previmmunecount = immunecount;
		previnfectioncount = infectioncount;
		// Clear under-attack target
		for (int i = 0; i < group_count; i++) {
			groups[i].underattack = 0;
			groups[i].target = NULL;
		}

		// Resort by effective power each round (effective power changes after each round)
		qsort (effectivepower_sorted, group_count, sizeof *effectivepower_sorted, effectivepower_cmp);

		// Selection round, in order of effective power
		// Determine target
		for (int i = 0; i < group_count; i++) {

			struct group* attacker = effectivepower_sorted[i];
			struct group* target = findattackgroup(attacker, groups, group_count);
			attacker->target = target;
			if (target) {
				target->underattack  = 1;
			}

		}

		// attack round in order of initiative
		for (int i = 0; i < group_count; i++) {
			struct group *attacker = initiative_sorted[i];
			struct group* target = attacker->target;

			// Unit count must also be tested here, because it can decrease during attack
			if (target && attacker->unitcount != 0) {
		
				int ep = effectivepower(attacker); // groups[i].effectivepower;
				if (attacker->attack & target->weakness) ep = ep + ep;

				// Theoretical not possible, because in selection round this is ruled out
				if (attacker->attack & target->immunity) ep = 0;

				int kills = ep / target->hitpoints;

				target->unitcount = target->unitcount - kills;

				if (target->unitcount < 0)
					target->unitcount = 0;
			}
		}

		// Check for winner
		infectioncount = 0;
		immunecount = 0;
		for (int i = 0; i < group_count; i++) {	
			switch(groups[i].army) {
			case ARMY_IMMUNE: immunecount += groups[i].unitcount; break;
			case ARMY_INFECTION: infectioncount += groups[i].unitcount; break;
			default:
				fprintf (stderr, "Internal error\n");
				exit(EXIT_FAILURE);
			}
		}

		// Stalemate detection, both counts don't change --> Return as if infection wins
		if (previmmunecount == immunecount && previnfectioncount == infectioncount) // Stale-mate 
			return -1;
	} while (immunecount != 0 && infectioncount);

	return immunecount - infectioncount;
	
}

#define BOOST_UPPER 10000
int main(void)
{
	// Should be enough
	char line[1000];
	
	struct group initgroups[GROUPS_MAX];
	int group_count = 0;

	// Read data into initgroups
	int army = ARMY_IMMUNE;
	while (fgets(line, sizeof line, stdin) != NULL) {
		if (group_count >= GROUPS_MAX) {
			fprintf (stderr, "Too many groups!\n");
			return EXIT_FAILURE;
		}
		if (parse(line, initgroups + group_count , &army)) {
			// Fill the lists that must be sorted later for the
			// ordered processing of selection and attack
			group_count++;
		}
	}


	// Initialize from loaded value
	int boost = 1;
	int result;
	do {
		struct group groups[GROUPS_MAX];
		memcpy(groups, initgroups, sizeof groups);
		for (int i = 0; i < group_count; i++)
			if (groups[i].army == ARMY_IMMUNE)
				groups[i].damage += boost;
		result  = play(groups, group_count);
		if (result <= 0) 
			boost++;
	} while (result <= 0 && boost < BOOST_UPPER);
	if (boost < BOOST_UPPER)
		printf ("Best boost %d with %d remaining\n", boost, result);
	else
		printf("Boost reached upper limit\n");

	return 0;
}
