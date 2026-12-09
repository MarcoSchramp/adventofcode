#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define DEP_NONE	1
#define DEP_RELATIVE	2
#define DEP_BETWEEN	3
struct dependency {
	// Type of dependency
	int dependencytype;
	// Depending on the type, one element of the union is filled
	// For these cases I would have loved to have C++ :) as this would 
	// organize code easier
	union {
		// Data for DEP_NONE
		struct {
			long x;
			long y;
		} none;
		// Data for DEP_RELATIVE
		struct {
			struct node* node;
			long dx;
			long dy;
		} relative;
		// Data for DEP_between
		struct {
			struct node* node1;
			struct node* node2;
		} between;
	} dependency;
};

#define DEPENDENCIES_MAX 10
struct node {
	// Index into nodes[] array
	size_t index;
	// Name used for lookup
	char* name;

	// Flag to indicate that this code is fixed in space (has a DEP_NONE dependency)
	int isfixed;

	// Array of dependencies
	size_t dependencycount;
	struct dependency dependencies[DEPENDENCIES_MAX];

	// Index into matrix when calculating the reduced set of nodes that must be solved
};

// This matrix is used for a gaussion elimination
// Most often this is only done for additional value column, but here we use 2
// becasue the problem is in 2 D.
#define VALUECOLUMNS 2
struct matrix {
	long ** m;
	size_t rows;
	size_t cols;
};


#define NODES_MAX 1000
struct node nodes[NODES_MAX];
size_t nodes_max = 0;

void error(char *s, ...)
{
	va_list args;
	va_start (args, s);
	vfprintf (stderr, s, args);
	va_end(args);
	exit(EXIT_FAILURE);
}

long parsenumber(char *s)
{
	char* end;
	long l = strtol(s, &end, 10);
	if (*end) error ("Expected numeric value\n");
	return l;
}

struct node *findnode(char *name) {
	for (size_t i = 0; i < nodes_max; i++)
		if (!strcmp(nodes[i].name, name))
			return &nodes[i];
	return NULL;
}

struct node *upsertnode(char *name)
{
	struct node* found = findnode(name);
	if (found) return found;

	// Not found, add to list
	if (nodes_max >= NODES_MAX)
		error ("Too many nodes in input");
	nodes[nodes_max].index = nodes_max;
	nodes[nodes_max].name = strdup(name);
	nodes[nodes_max].isfixed = 0;
	if (!nodes[nodes_max].name) error ("Out of memory\n");
	nodes[nodes_max].dependencycount = 0;
	return &nodes[nodes_max++];
}

void adddependency(struct node* node, struct dependency dep)
{
	if (node->dependencycount == DEPENDENCIES_MAX) error ("too many dependencies!");
	if (dep.dependencytype == DEP_NONE)
		node->isfixed = 1;
	node->dependencies[node->dependencycount++] = dep;
}

void parseline(char* line)
{
	struct dependency newdependency;

	static char sep[] = ", \t\n\r";
	char* name = strtok(line, sep);
	if (!name) return ; // Ignore empty lines
	char *is = strtok (NULL, sep);
	if (!is || strcmp(is, "is")) error ("Expected keyword \"is\"\n");
	char *betweenoratornumber = strtok(NULL, sep);
	if (!betweenoratornumber) 
		error("Expected keyword \"between\" or \"at\" or a numeric value\n");
	else if (!strcmp(betweenoratornumber, "between")) {
		// Parse between structure
		char* dependency1_name = strtok(NULL, sep);
		if (!dependency1_name) error ("Expected node name\n");
		char *and = strtok (NULL, sep);
		if (!and || strcmp(and, "and")) error ("Expected comma\n");
		char* dependency2_name = strtok(NULL, sep);
		if (!dependency2_name) error ("Expected node name\n");

		struct node* basenode = upsertnode(name);
		struct node* node1 = upsertnode(dependency1_name);
		struct node* node2 = upsertnode(dependency2_name);

		newdependency.dependencytype = DEP_BETWEEN;
		newdependency.dependency.between.node1 = node1;
		newdependency.dependency.between.node2 = node2;

		adddependency(basenode, newdependency);
	}
	else if (!strcmp(betweenoratornumber, "at")) {
		// Parse at structure
		char * x_s = strtok(NULL, sep);
		if (!x_s) error ("Expected number\n");
		long x = parsenumber(x_s);
		char * y_s = strtok(NULL, sep);
		if (!y_s) error ("Expected number\n");
		long y = parsenumber(y_s);

		struct node* basenode = upsertnode(name);
		newdependency.dependencytype = DEP_NONE;
		newdependency.dependency.none.x = x;
		newdependency.dependency.none.y = y;
		adddependency(basenode, newdependency);
	}
	else {
		// Must be distance from structure
		long dx = parsenumber(betweenoratornumber);
		char *dy_s = strtok (NULL, sep);
		if (!dy_s) error ("Expected number value\n");
		long dy = parsenumber(dy_s);
		char *from  = strtok (NULL, sep);
		if (!from || strcmp(from, "from")) error ("Expected keyword \"from\"\n");
		
		char* othername = strtok(NULL, sep);
		if (!othername) error ("Expected node name\n");

		struct node* basenode = upsertnode(name);
		struct node* node = upsertnode(othername);

		newdependency.dependencytype = DEP_RELATIVE;
		newdependency.dependency.relative.node = node;
		newdependency.dependency.relative.dx = dx;
		newdependency.dependency.relative.dy = dy;

		adddependency(basenode, newdependency);
	}
	char* eol_detection = strtok(NULL, sep);
	if (eol_detection) error ("Unexpected input after valid line\n");
}

void printmatrix(struct matrix* m) 
{
	for (size_t row = 0; row < m->rows; row++) {
		for (size_t col = 0 ; col < m->cols; col++)
			printf("%2ld ", m->m[row][col]);
		printf ("\n");
	}
}

struct matrix* newmatrix(size_t rows, size_t cols )
{
	struct matrix* matrix = malloc(sizeof *matrix);
	if (!matrix) error ("Matrix: out of memory\n");
	if (!(matrix->m = malloc (rows * sizeof *matrix->m))) error ("Out of memory\n");
	for (size_t i = 0; i < rows; i++) 
		if (!(matrix->m[i] = calloc (cols, sizeof **matrix->m)))
			error ("matrix->m: Out of memory\n");
	matrix->rows = rows;
	matrix->cols = cols;
	return matrix;
}

void swaprow(struct matrix* m, size_t row1, size_t row2)
{
	for (size_t col = 0; col < m->cols; col++) {
		long tmp = m->m[row1][col];
		m->m[row1][col] = m->m[row2][col];
		m->m[row2][col] = tmp;
	}
}

// Eliminates row2 using row1 and the value in [row1][col] as pivot value
// return 0 when the elimination has no effect, 
// 1 when it had effect
int eliminaterow(struct matrix* m, size_t row1, size_t row2, size_t col)
{
	if (!m->m[row1][col])
		 //error("Cannot eliminate row % using the pivot value at (%d, %d): value = 0\n", row2, row1, col);
		return 0;

	// Optimization --> if this value is zero, then the elimination has nothing to eliminate
	// So save some CPU here
	// Since our matrix is sparse, this will optimize a lot!
	if (m->m[row2][col] == 0)
		return 0;

	// A trick to keep whole numbers
	if (m->m[row2][col] % m->m[row1][col]) {
		long factor = m->m[row1][col];
		for (size_t c = 0; c < m->cols; c++)
			m->m[row2][c] *= factor;
	}


	long factor = m->m[row2][col] / m->m[row1][col];
	for (size_t c = 0; c < m->cols; c++)
		m->m[row2][c] -= m->m[row1][c] * factor;
	return 1;
}

		
void gaussian(struct matrix* m)
{
	// Lower triangle empty
	size_t limit = m->rows < m->cols - VALUECOLUMNS ? m->rows : m->cols - VALUECOLUMNS;
	size_t pivotcol = 0;

	printf ("limit = %zd\n", limit);
	for (size_t row = 0; row < limit && pivotcol < m->cols - VALUECOLUMNS; row++, pivotcol++) {
		while (pivotcol < m->cols - VALUECOLUMNS && m->m[row][pivotcol] == 0)  {
			for (size_t row2 = row+1; row2 < m->rows; row2++) 
				if (m->m[row2][pivotcol]) {
					swaprow(m, row, row2);
					break;
				}
			if (m->m[row][pivotcol] == 0) 
				pivotcol++;
		}
		if (pivotcol < m->cols - VALUECOLUMNS) {
			for (size_t row2 = 0; row2 < m->rows; row2++) 
					if (row2 != row)
						eliminaterow(m, row, row2, pivotcol);
		}
	}
}

long getanswer(struct matrix* m, size_t index, size_t valuecolumn)
{
	for (size_t row = 0; row < m->rows; row++) {
		// Wait until we find the diagonal (as both upper and lower have been cleared)
		if (m->m[row][index] == 0) continue;
		for (size_t col = 0; col < m->cols - VALUECOLUMNS; col++) {
			// Double value on row-->no unique solution
			if (col != index && m->m[row][col] != 0) {
				printf ("Answer is not unique\n");
				return -1;
			}
			if (m->m[row][valuecolumn] % m->m[row][index]) {
				printf ("Anwser is a fraction %ld / %ld = %f!\n", m->m[row][valuecolumn] , m->m[row][index], ((double) m->m[row][valuecolumn]) / m->m[row][index]);
				return -1;
			}
			return m->m[row][valuecolumn] / m->m[row][index];
		}
	}
	printf ("Unconstrained solution\n");
	return -1;
}

int main(void)
{
	char *line = NULL;
	size_t line_size = 0;
	size_t dependencycount = 0;

	while (getline(&line, &line_size, stdin) != -1) {
		parseline(line);
		dependencycount++;
	}
	free(line);

	
	struct matrix* matrix = newmatrix(dependencycount > nodes_max ? dependencycount : nodes_max, nodes_max + VALUECOLUMNS);
	int row = 0;
	for (struct node* node = nodes; node - nodes < (ssize_t) nodes_max; node++) {
		for (struct dependency* dependency = node->dependencies;
		     dependency - node->dependencies  < (ssize_t) node->dependencycount;
		     dependency++) {

			switch (dependency->dependencytype) {
				case DEP_NONE:
					matrix->m[row][node->index] += 1;
					matrix->m[row][nodes_max] = dependency->dependency.none.x;
					matrix->m[row][nodes_max+1] = dependency->dependency.none.y;
					break;
				case DEP_BETWEEN:
					matrix->m[row][node->index] = -2;
					matrix->m[row][dependency->dependency.between.node1->index] += 1;
					matrix->m[row][dependency->dependency.between.node2->index] += 1;
					break;
				case DEP_RELATIVE:
					matrix->m[row][node->index] = 1;
					matrix->m[row][dependency->dependency.relative.node->index] += -1;
					matrix->m[row][nodes_max] = dependency->dependency.relative.dx;
					matrix->m[row][nodes_max+1] = dependency->dependency.relative.dy;
					break;
				default:
					printf ("unexpected dependency %d\n", dependency->dependencytype);
			}
			row++;
		}
	}

	gaussian (matrix);

	struct node* shovel = findnode("SHOVEL");
	fprintf (stderr, "Shovel is at (%ld,%ld)\n", getanswer(matrix, shovel->index, nodes_max), getanswer(matrix, shovel->index, nodes_max + 1));

	struct node* x = findnode("X");
	fprintf (stderr, "X is at (%ld,%ld)\n", getanswer(matrix, x->index, nodes_max), getanswer(matrix, x->index, nodes_max + 1));

	for (size_t i = 0; i < nodes_max; i++)
		free(nodes[i].name);
	return EXIT_SUCCESS;

}
