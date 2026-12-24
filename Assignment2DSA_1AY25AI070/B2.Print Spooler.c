
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAP 4

typedef struct {
    int id;
    char name[32];
} Job;

Job *queue;

int front = 0;
int rear = 0;
int cap = INITIAL_CAP;

int isEmpty(void) {
    return front == rear;
}

int isFull(void) {
    return (rear + 1) % cap == front;
}

/* Display queue status */
void state(const char *what) {
    int i;
    int used;

    printf("%-14s front=%d rear=%d cap=%d  [",
           what, front, rear, cap);

    for (i = 0; i < cap; i++) {
        used = 0;

        if (!isEmpty()) {
            if (front < rear)
                used = (i > front && i <= rear);
            else
                used = (i > front || i <= rear);
        }

        if (used)
            printf(" J%d", queue[i].id);
        else
            printf(" --");
    }

    printf(" ]\n");
}

/* Increase queue capacity */
void resize(void) {
    Job *newQueue;
    int k = 1;
    int i;

    newQueue = (Job *)malloc(2 * cap * sizeof(Job));

    if (newQueue == NULL) {
        printf("malloc failed\n");
        free(queue);
        exit(1);
    }

    if (front < rear) {
        /* Queue has not wrapped */
        for (i = front + 1; i <= rear; i++) {
            newQueue[k++] = queue[i];
        }

        printf("   [resize %d -> %d : queue had NOT wrapped]\n",
               cap, 2 * cap);
    }
    else {
        /* Queue has wrapped */
        for (i = front + 1; i < cap; i++) {
            newQueue[k++] = queue[i];
        }

        for (i = 0; i <= rear; i++) {
            newQueue[k++] = queue[i];
        }

        printf("   [resize %d -> %d : queue HAD wrapped]\n",
               cap, 2 * cap);
    }

    free(queue);

    queue = newQueue;
    front = 0;
    rear = k - 1;
    cap = cap * 2;
}

/* Add a job */
void addJob(int id, const char *name) {
    if (isFull()) {
        resize();
    }

    rear = (rear + 1) % cap;

    queue[rear].id = id;

    strncpy(queue[rear].name, name, 31);
    queue[rear].name[31] = '\0';
}

/* Process a job */
void processJob(void) {
    if (isEmpty()) {
        printf("Queue empty\n");
        return;
    }

    front = (front + 1) % cap;

    printf("   processed J%d (%s)\n",
           queue[front].id,
           queue[front].name);
}

/* Display all jobs */
void display(void) {
    int i;

    if (isEmpty()) {
        printf("Queue empty\n");
        return;
    }

    i = (front + 1) % cap;

    while (1) {
        printf("   Job %d : %s\n",
               queue[i].id,
               queue[i].name);

        if (i == rear)
            break;

        i = (i + 1) % cap;
    }
}

/* Main function */
int main(void) {
    int ch, id;
    char name[32];

    queue = (Job *)malloc(cap * sizeof(Job));

    if (queue == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    do {
        printf("\n1.Add 2.Process 3.Display 4.Front/Rear/Capacity 0.Exit : ");

        if (scanf("%d", &ch) != 1)
            break;

        switch (ch) {

            case 1:
                printf("Job id and name: ");

                if (scanf("%d %31s", &id, name) != 2) {
                    printf("Invalid input\n");
                    free(queue);
                    return 1;
                }

                addJob(id, name);
                state("add");
                break;

            case 2:
                processJob();
                state("process");
                break;

            case 3:
                display();
                break;

            case 4:
                printf("front=%d rear=%d capacity=%d (usable %d)\n",
                       front, rear, cap, cap - 1);
                break;

            case 0:
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (ch != 0);

    free(queue);

    return 0;
}

