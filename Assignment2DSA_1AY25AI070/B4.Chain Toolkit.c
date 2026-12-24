
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* -------- SINGLY LINKED LIST -------- */

typedef struct node *list_pointer;

struct node {
    int data;
    list_pointer link;
};

/* Create a new node */
list_pointer getnode(int x) {
    list_pointer p = (list_pointer)malloc(sizeof(struct node));

    if (p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    p->data = x;
    p->link = NULL;

    return p;
}

/* Insert at front */
void insert_front(list_pointer *ptr, int x) {
    list_pointer t = getnode(x);

    t->link = *ptr;
    *ptr = t;
}

/* Insert at end */
void insert_end(list_pointer *ptr, int x) {
    list_pointer t = getnode(x);
    list_pointer p = *ptr;

    if (p == NULL) {
        *ptr = t;
        return;
    }

    while (p->link != NULL)
        p = p->link;

    p->link = t;
}

/* Insert after a given key */
int insert_after(list_pointer *ptr, int key, int x) {
    list_pointer p;

    for (p = *ptr; p != NULL; p = p->link) {
        if (p->data == key) {
            list_pointer t = getnode(x);

            t->link = p->link;
            p->link = t;

            return 1;
        }
    }

    return 0;
}

/* Delete a node by key */
int delete_key(list_pointer *ptr, int key) {
    list_pointer node = *ptr;
    list_pointer trail = NULL;

    while (node != NULL && node->data != key) {
        trail = node;
        node = node->link;
    }

    if (node == NULL)
        return 0;

    if (trail == NULL)
        *ptr = node->link;
    else
        trail->link = node->link;

    free(node);

    return 1;
}

/* Search an element */
int search(list_pointer p, int key) {
    int pos = 1;

    while (p != NULL) {
        if (p->data == key)
            return pos;

        p = p->link;
        pos++;
    }

    return 0;
}

/* Find length */
int length(list_pointer p) {
    int count = 0;

    while (p != NULL) {
        count++;
        p = p->link;
    }

    return count;
}

/* Display linked list */
void display(list_pointer p) {
    printf("   ");

    if (p == NULL) {
        printf("NULL\n");
        return;
    }

    while (p != NULL) {
        printf("%d -> ", p->data);
        p = p->link;
    }

    printf("NULL\n");
}

/* Reverse linked list using lead, middle and trail */
list_pointer invert(list_pointer lead) {
    list_pointer middle = NULL;
    list_pointer trail;

    while (lead != NULL) {
        trail = middle;
        middle = lead;
        lead = lead->link;
        middle->link = trail;
    }

    return middle;
}

/* Concatenate two linked lists */
list_pointer concatenate(list_pointer a, list_pointer b) {
    list_pointer p;

    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    p = a;

    while (p->link != NULL)
        p = p->link;

    p->link = b;

    return a;
}

/* Free all linked list nodes */
void destroy(list_pointer *ptr) {
    list_pointer t;

    while (*ptr != NULL) {
        t = *ptr;
        *ptr = (*ptr)->link;
        free(t);
    }
}


/* -------- LINKED STACK AND QUEUE -------- */

typedef struct cnode *cptr;

struct cnode {
    char ch;
    cptr link;
};

/* Push into linked stack */
void spush(cptr *top, char c) {
    cptr t = (cptr)malloc(sizeof(struct cnode));

    if (t == NULL) {
        printf("Stack memory allocation failed!\n");
        exit(1);
    }

    t->ch = c;
    t->link = *top;
    *top = t;
}

/* Pop from linked stack */
char spop(cptr *top) {
    cptr t;
    char c;

    t = *top;
    c = t->ch;

    *top = t->link;

    free(t);

    return c;
}

/* Insert into linked queue */
void enqueue(cptr *front, cptr *rear, char c) {
    cptr t = (cptr)malloc(sizeof(struct cnode));

    if (t == NULL) {
        printf("Queue memory allocation failed!\n");
        exit(1);
    }

    t->ch = c;
    t->link = NULL;

    if (*rear == NULL)
        *front = t;
    else
        (*rear)->link = t;

    *rear = t;
}

/* Delete from linked queue */
char dequeue(cptr *front, cptr *rear) {
    cptr t;
    char c;

    t = *front;
    c = t->ch;

    *front = t->link;

    if (*front == NULL)
        *rear = NULL;

    free(t);

    return c;
}

/* Check palindrome */
void palindrome(const char *w) {
    cptr top = NULL;
    cptr front = NULL;
    cptr rear = NULL;

    int i, ok = 1;

    /* Insert characters into stack and queue */
    for (i = 0; w[i] != '\0'; i++) {
        spush(&top, w[i]);
        enqueue(&front, &rear, w[i]);
    }

    printf("\n--- PALINDROME CHECK ---\n");

    /* Compare stack and queue elements */
    while (top != NULL) {
        char s = spop(&top);
        char q = dequeue(&front, &rear);

        printf("Pop = %c, Dequeue = %c -> %s\n",
               s, q, s == q ? "MATCH" : "MISMATCH");

        if (s != q)
            ok = 0;
    }

    printf("\n\"%s\" %s a palindrome.\n",
           w, ok ? "IS" : "IS NOT");
}


/* -------- MAIN FUNCTION -------- */

int main(void) {
    list_pointer A = NULL;
    list_pointer B = NULL;

    int ch, x, k;

    do {
        printf("\n========== CHAIN TOOLKIT ==========\n");

        printf("1. Insert at front\n");
        printf("2. Insert at end\n");
        printf("3. Insert after key\n");
        printf("4. Delete by key\n");
        printf("5. Search\n");
        printf("6. Display\n");
        printf("7. Length\n");
        printf("8. Invert linked list\n");
        printf("9. Concatenate A and B\n");
        printf("10. Add element to B\n");
        printf("11. Palindrome check\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &ch) != 1)
            break;

        switch (ch) {

            case 1:
                printf("Enter element: ");
                scanf("%d", &x);

                insert_front(&A, x);
                display(A);
                break;

            case 2:
                printf("Enter element: ");
                scanf("%d", &x);

                insert_end(&A, x);
                display(A);
                break;

            case 3:
                printf("Enter key and new element: ");
                scanf("%d %d", &k, &x);

                if (!insert_after(&A, k, x))
                    printf("Key %d not found!\n", k);

                display(A);
                break;

            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &k);

                if (!delete_key(&A, k))
                    printf("Key %d not found!\n", k);
                else
                    printf("Element deleted successfully.\n");

                display(A);
                break;

            case 5:
                printf("Enter element to search: ");
                scanf("%d", &k);

                x = search(A, k);

                if (x)
                    printf("%d found at position %d\n", k, x);
                else
                    printf("%d not found!\n", k);

                break;

            case 6:
                printf("\nList A: ");
                display(A);

                printf("List B: ");
                display(B);
                break;

            case 7:
                printf("Length of A = %d\n", length(A));
                break;

            case 8:
                A = invert(A);

                printf("Reversed list:\n");
                display(A);
                break;

            case 9:
                A = concatenate(A, B);
                B = NULL;

                printf("Lists concatenated successfully.\n");
                display(A);
                break;

            case 10:
                printf("Enter element for List B: ");
                scanf("%d", &x);

                insert_end(&B, x);

                printf("List B: ");
                display(B);
                break;

            case 11: {
                char w[100];

                printf("Enter a word: ");
                scanf("%99s", w);

                palindrome(w);
                break;
            }

            case 0:
                printf("Exiting Chain Toolkit...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (ch != 0);

    /* Release all allocated memory */
    destroy(&A);
    destroy(&B);

    return 0;
}

