// Define MERGESORT macro for sorting unsorted list and merging sorted lists
// Usage: MERGESORT(NAME, TYPE, int CMP(type*, type *))
// 
// The name NAME can be anything. It is used to construct the functions name_sortlist and name_mergelist. The name
// must be an identifier.
//
// The functions implement the following prototype:
//  static TYPE* name_sortlist(TYPE* list);
//	list: unsorted list of type TYPE
//	returns: head of the sorted list, sorted using the sorter cmp
//  static TYPE* name_mergelist(TYPE* left, TYPE *right);
//	left: sorted list of type TYPE
//	right: sorted list of type TYPE
//	returns: head of the sorted list, sorted using the sorter cmp
// 
// The type TYPE must be a structure with a member with identifier "next". It's a pointer to the type TYPE
// passed to the macro. Typedefs of a struct is also acceptable.
// The comparator CMP is name or pointer to a function of type
//	int cmp(TYPE* left, TYPE* right).
// It must return non-zero (1) when left before right , return 0 if right is sorted before left
//
// Example:
// /* structure that matches requirement */
// struct mystruct {
//	struct mystruct* next;
//	int counter;
// };
// 
// /* Comparator function to sort in ascending order */
// int mystructcmp (struct mystruct* left, struct mystruct* right)
// { return left->counter <= right->counter; }
//
// /* Expand the macro --> defines mystruct_sortlist() and mystruct_mergelist */
// MERGESORT (mystruct, struct mystruct, mystructcmp)
//
// /* Very simplified usage */
// void sample(void)
// {
//	struct mystruct* mystructlist = /*  build an unsorted list */;
//	mystructlist = mystruct_sortlist(mystructlist);
//	/* Now the list is sorted */
//
//	struct mystruct* mystructlist2 = /*  build an unsorted list */;
//	mystructlist2 = mystruct_sortlist(mystructlist2);
//
//	/* Merge two sorted lists into one */
//	struct mystruct* mergedlist = mystruct_mergelist(mystructlist, mystructlist2);
// }



// Merge sort
#define MERGESORT(NAME, TYPE, CMP) \
static TYPE* NAME##_mergelist(TYPE* left, TYPE* right) \
{\
	TYPE *result = NULL; \
	TYPE **rtarget = &result; \
	while (left && right) { \
		if (CMP(left, right)) { \
			*rtarget = left; \
			rtarget = &(left->next); \
			left = left->next; \
		} \
		else { \
			*rtarget = right; \
			rtarget = &(right->next); \
			right = right->next; \
		} \
	} \
	*rtarget = left ? left : right; \
	return result; \
}\
static TYPE* NAME##_sortlist(TYPE* r) \
{ \
	if (r == NULL) return r; \
	if (r->next == NULL) return r; \
	int i = 0; \
	TYPE *right = NULL; \
	TYPE *left = NULL; \
	while (r) { \
		TYPE *n = r->next; \
		if ((i = !i)) { \
			r->next = left; \
			left = r; \
		} \
		else { \
			r->next = right; \
			right = r; \
		} \
		r = n; \
	} \
	left = NAME##_sortlist(left); \
	right = NAME##_sortlist(right); \
	return NAME##_mergelist(left, right); \
}
