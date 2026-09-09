#include <stdio.h>
#include <stdlib.h>

#define LEFT	0
#define	RIGHT	1

#define STATE_A	0
#define STATE_B	1
#define STATE_C	2
#define STATE_D	3
#define STATE_E	4
#define STATE_F	5

// These are the actions taken in every step
struct actions {
	int write;  	// A value is written
	int move;	// The current position changes
	int next;	// The machine goes into a next state
} ;

// For every state, two actions are possible, depending on the current value
// being 0 or 1
struct statemachine {
	struct actions actions[2];
};

// The machine knows 6 states, for each state the actions are defined below
struct statemachine machine[6] = {
	/* STATE_A */ {{{  1, RIGHT, STATE_B }, { 0, RIGHT, STATE_F }}},
	/* STATE_B */ {{{  0, LEFT , STATE_B }, { 1, LEFT , STATE_C }}},
	/* STATE_C */ {{{  1, LEFT , STATE_D }, { 0, RIGHT, STATE_C }}},
	/* STATE_D */ {{{  1, LEFT , STATE_E }, { 1, RIGHT, STATE_A }}},
	/* STATE_E */ {{{  1, LEFT , STATE_F }, { 0, LEFT , STATE_D }}},
	/* STATE_F */ {{{  1, RIGHT, STATE_A }, { 0, LEFT , STATE_E }}} 
};


// The tape is endless, using an array is trick, but a double linked list makes 
// is very easy. element 0 [LEFT] points to the position on the left
// element 1 [RIGHT] points to the position on the right
struct tape {
	struct tape* next[2];
	int value;
};

// We ran out of tape, add one position to the left or the right
void appendtape(struct tape *tape, int direction)
{
	struct tape* new = malloc (sizeof *new);
	new->value = 0;
	new->next[0] = NULL;
	new->next[1] = NULL;
	tape->next[direction] = new;
	new->next[1 - direction] = tape;
}


int main()
{
	// This is the first piece of tape (1 position only)
	struct tape tape;
	tape.value = 0;
	tape.next[0] = NULL;
	tape.next[1] = NULL;


	// Define the current position
	struct tape* current = &tape;

	// Start state is state A
	int state = STATE_A;

	// Run through the number of iterations
	for (int i = 0; i < 12964419 ; i++) {

		// Find the action, given the machine state and the current position value
		struct actions* actions= &machine[state].actions[current->value];

		// Execute the actions
		// Update the value on the current position
		current->value = actions->write;

		// Check if we run out of tape, if so, add some tape to the end
		if (current->next[actions->move] == NULL)
			appendtape(current, actions->move);

		// Make the new current
		current = current->next[actions->move];

		// Set the next state
		state = actions->next;
	} 

	// Count all the ones on the right and left

	int sum = 0;
	for (struct tape* right = &tape; right ; right = right->next[RIGHT])
		sum += right->value;
	for (struct tape* left = tape.next[LEFT]; left ; left = left->next[LEFT])
		sum += left->value;

	printf ("Diagnostic checksum = %d\n", sum);


	return 0;
}
