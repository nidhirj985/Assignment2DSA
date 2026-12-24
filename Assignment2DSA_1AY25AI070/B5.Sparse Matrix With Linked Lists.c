
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 50

typedef enum { head, entry } tagfield;

typedef struct matrix_node *matrix_pointer;

typedef struct {
    int row;
    int col;
    int value;
} entry_node;

struct matrix_node {
    matrix_pointer down;
    matrix_pointer right;
    tagfield tag;

    union {
        matrix_pointer next;
        entry_node entry;
    } u;
};

matrix_pointer hdnode[MAX_SIZE];

int allocated = 0;
int g_terms = 0;

/* Create a new node */
matrix_pointer new_node(void)
{
    matrix_pointer p = (matrix_pointer)malloc(sizeof(struct matrix_node));

    if (p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    allocated++;
    return p;
}

/* Read and create sparse matrix */
matrix_pointer mread(void)
{
    int rows, cols, terms;
    int heads, i;
    int row, col, value;
    int previous_row = -1;
    int previous_col = -1;

    matrix_pointer master;
    matrix_pointer temp;
    matrix_pointer last;

    printf("Enter rows, columns and number of terms: ");

    if (scanf("%d %d %d", &rows, &cols, &terms) != 3) {
        printf("Invalid input!\n");
        exit(1);
    }

    if (rows <= 0 || cols <= 0 ||
        rows > MAX_SIZE || cols > MAX_SIZE ||
        terms < 0 || terms > rows * cols) {
        printf("Invalid matrix dimensions or number of terms!\n");
        exit(1);
    }

    g_terms = terms;

    heads = (rows > cols) ? rows : cols;

    /* Create master node */
    master = new_node();
    master->tag = entry;
    master->u.entry.row = rows;
    master->u.entry.col = cols;
    master->u.entry.value = terms;

    /* Create head nodes */
    for (i = 0; i < heads; i++) {
        hdnode[i] = new_node();

        hdnode[i]->tag = head;
        hdnode[i]->right = hdnode[i];
        hdnode[i]->down = hdnode[i];
        hdnode[i]->u.next = hdnode[i];
    }

    printf("Enter %d triples (row column value) in row-major order:\n",
           terms);

    last = hdnode[0];

    /* Read non-zero elements */
    for (i = 0; i < terms; i++) {

        if (scanf("%d %d %d", &row, &col, &value) != 3) {
            printf("Invalid triple input!\n");
            exit(1);
        }

        if (row < 0 || row >= rows ||
            col < 0 || col >= cols || value == 0) {
            printf("Invalid matrix element!\n");
            exit(1);
        }

        /* Check row-major order */
        if (row < previous_row ||
            (row == previous_row && col <= previous_col)) {
            printf("Triples must be entered in row-major order "
                   "without duplicate positions!\n");
            exit(1);
        }

        previous_row = row;
        previous_col = col;

        /* Close the previous row list */
        if (row != (last == hdnode[0] ? row : previous_row)) {
            /* No operation needed here */
        }

        if (i > 0 && row !=
            (temp = last)->u.entry.row) {

            last->right = hdnode[temp->u.entry.row];
            last = hdnode[row];
        }

        /* Create entry node */
        temp = new_node();

        temp->tag = entry;
        temp->u.entry.row = row;
        temp->u.entry.col = col;
        temp->u.entry.value = value;

        /* Link into row list */
        last->right = temp;
        last = temp;

        /* Link into column list */
        hdnode[col]->u.next->down = temp;
        hdnode[col]->u.next = temp;
    }

    /* Close the final row list */
    if (terms > 0) {
        last->right = hdnode[last->u.entry.row];
    }

    /* Close all column lists */
    for (i = 0; i < cols; i++) {
        hdnode[i]->u.next->down = hdnode[i];
    }

    /* Connect head nodes and master node */
    for (i = 0; i < heads - 1; i++) {
        hdnode[i]->u.next = hdnode[i + 1];
    }

    hdnode[heads - 1]->u.next = master;
    master->right = hdnode[0];

    return master;
}

/* Display complete matrix */
void mwrite(matrix_pointer master)
{
    int rows = master->u.entry.row;
    int cols = master->u.entry.col;
    int i, j;

    matrix_pointer p;

    for (i = 0; i < rows; i++) {

        p = hdnode[i]->right;

        for (j = 0; j < cols; j++) {

            if (p != hdnode[i] && p->u.entry.col == j) {
                printf("%5d", p->u.entry.value);
                p = p->right;
            }
            else {
                printf("%5d", 0);
            }
        }

        printf("\n");
    }
}

/* Calculate sum of each column */
void column_sums(matrix_pointer master)
{
    int cols = master->u.entry.col;
    int j, sum;

    matrix_pointer p;

    for (j = 0; j < cols; j++) {

        sum = 0;
        p = hdnode[j]->down;

        while (p != hdnode[j]) {
            sum += p->u.entry.value;
            p = p->down;
        }

        printf("Column %d sum = %d\n", j, sum);
    }
}

/* Free all allocated nodes */
void merase(matrix_pointer *master)
{
    int rows, cols, heads;
    int i;

    matrix_pointer p;
    matrix_pointer q;

    if (master == NULL || *master == NULL)
        return;

    rows = (*master)->u.entry.row;
    cols = (*master)->u.entry.col;

    heads = (rows > cols) ? rows : cols;

    /* Free entry nodes through row lists */
    for (i = 0; i < rows; i++) {

        p = hdnode[i]->right;

        while (p != hdnode[i]) {
            q = p->right;
            free(p);
            p = q;
        }
    }

    /* Free head nodes */
    for (i = 0; i < heads; i++) {
        free(hdnode[i]);
        hdnode[i] = NULL;
    }

    /* Free master node */
    free(*master);
    *master = NULL;
}

/* Main function */
int main(void)
{
    matrix_pointer a;

    int rows, cols, heads;
    int expected;

    a = mread();

    rows = a->u.entry.row;
    cols = a->u.entry.col;

    heads = (rows > cols) ? rows : cols;

    expected = heads + g_terms + 1;

    printf("\nSparse Matrix (%d x %d):\n", rows, cols);

    mwrite(a);

    printf("\nTotal nodes allocated = %d\n", allocated);

    printf("Node count formula:\n");
    printf("max(rows, columns) + terms + 1\n");

    printf("%d + %d + 1 = %d\n",
           heads, g_terms, expected);

    if (allocated == expected)
        printf("Node count verification: MATCH\n");
    else
        printf("Node count verification: MISMATCH\n");

    printf("\nColumn Sums:\n");

    column_sums(a);

    merase(&a);

    printf("\nMemory released successfully.\n");

    return 0;
}

