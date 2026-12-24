
#include <stdio.h>
#include <stdlib.h>

typedef struct node *nodePointer;

struct node {
    nodePointer llink;
    int data;
    nodePointer rlink;
};

/* Create head node */
nodePointer createHead()
{
    nodePointer head = (nodePointer)malloc(sizeof(struct node));

    if (head == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    head->llink = head;
    head->rlink = head;

    return head;
}

/* Insert after a given node */
void dinsert(nodePointer node, nodePointer newnode)
{
    newnode->rlink = node->rlink;
    newnode->llink = node;

    node->rlink->llink = newnode;
    node->rlink = newnode;
}

/* Delete a node */
void ddelete(nodePointer head, nodePointer deleted)
{
    if (deleted == head) {
        printf("Cannot delete head node!\n");
        return;
    }

    if (deleted == NULL) {
        printf("Node not found!\n");
        return;
    }

    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;

    free(deleted);
}

/* Search for a value */
nodePointer search(nodePointer head, int value)
{
    nodePointer ptr;

    for (ptr = head->rlink; ptr != head; ptr = ptr->rlink) {
        if (ptr->data == value)
            return ptr;
    }

    return NULL;
}

/* Display forward */
void displayForward(nodePointer head)
{
    nodePointer ptr;

    printf("Forward: ");

    for (ptr = head->rlink; ptr != head; ptr = ptr->rlink)
        printf("%d ", ptr->data);

    printf("\n");
}

/* Display backward */
void displayBackward(nodePointer head)
{
    nodePointer ptr;

    printf("Backward: ");

    for (ptr = head->llink; ptr != head; ptr = ptr->llink)
        printf("%d ", ptr->data);

    printf("\n");
}

/* Verify list */
int verify(nodePointer head)
{
    nodePointer ptr = head;

    do {
        if (ptr != ptr->llink->rlink ||
            ptr != ptr->rlink->llink)
            return 0;

        ptr = ptr->rlink;

    } while (ptr != head);

    return 1;
}

/* Main function */
int main()
{
    nodePointer head, newnode, ptr;
    int n, i, value, after, del;

    head = createHead();

    printf("CIRCULAR DOUBLY LINKED LIST\n");

    /* Insert elements */
    printf("\nEnter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        newnode = (nodePointer)malloc(sizeof(struct node));

        if (newnode == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }

        printf("Enter element %d: ", i + 1);
        scanf("%d", &newnode->data);

        dinsert(head->llink, newnode);
    }

    printf("\nOriginal List:\n");
    displayForward(head);
    displayBackward(head);

    /* Insert after a given value */
    printf("\nEnter value after which to insert: ");
    scanf("%d", &after);

    ptr = search(head, after);

    if (ptr != NULL) {
        newnode = (nodePointer)malloc(sizeof(struct node));

        if (newnode == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }

        printf("Enter new element: ");
        scanf("%d", &newnode->data);

        dinsert(ptr, newnode);

        printf("\nAfter insertion:\n");
        displayForward(head);
        displayBackward(head);
    }
    else {
        printf("Value not found!\n");
    }

    /* Delete a value */
    printf("\nEnter value to delete: ");
    scanf("%d", &del);

    ptr = search(head, del);

    if (ptr != NULL)
        ddelete(head, ptr);
    else
        printf("Value not found!\n");

    printf("\nAfter deletion:\n");
    displayForward(head);
    displayBackward(head);

    /* Try deleting head */
    printf("\nTrying to delete head node:\n");
    ddelete(head, head);

    /* Verify */
    printf("\nVerification: %s\n",
           verify(head) ? "PASS" : "FAIL");

    /* Delete all remaining nodes */
    while (head->rlink != head) {
        ddelete(head, head->rlink);
    }

    printf("\nAfter deleting all nodes:\n");
    displayForward(head);
    displayBackward(head);

    printf("\nVerification: %s\n",
           verify(head) ? "PASS" : "FAIL");

    free(head);

    return 0;
}

