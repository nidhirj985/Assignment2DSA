
#include <stdio.h>
#include <stdlib.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 10

int memory[MEMORY_SIZE];
int boundary[MAX_STACKS + 1], top[MAX_STACKS];
int n;

/* Display memory and stack information */
void show(void)
{
    int i, k, t;

    printf("   top      = [");
    for (i = 0; i < n; i++)
        printf(" %d", top[i]);
    printf(" ]\n");

    printf("   boundary = [");
    for (i = 0; i <= n; i++)
        printf(" %d", boundary[i]);
    printf(" ]\n");

    printf("   memory   = [");

    for (k = 0; k < MEMORY_SIZE; k++)
    {
        t = 0;

        while (k > boundary[t + 1])
            t++;

        if (k <= top[t])
            printf(" %2d", memory[k]);
        else
            printf("  .");
    }

    printf(" ]\n");
}

/* Find free space and shift stacks */
int stack_full(int i)
{
    int j, t, k;

    /* Look for free space on the right */
    for (j = i + 1; j < n; j++)
    {
        if (top[j] < boundary[j + 1])
        {
            printf("   stack_full(%d): free cell found in stack %d -> shifting stacks %d..%d RIGHT\n",
                   i, j, i + 1, j);

            for (t = j; t > i; t--)
            {
                for (k = top[t]; k > boundary[t]; k--)
                    memory[k + 1] = memory[k];

                boundary[t]++;
                top[t]++;
            }

            return 1;
        }
    }

    /* Look for free space on the left */
    for (j = i - 1; j >= 0; j--)
    {
        if (top[j] < boundary[j + 1])
        {
            printf("   stack_full(%d): free cell found in stack %d -> shifting stacks %d..%d LEFT\n",
                   i, j, j + 1, i);

            for (t = j + 1; t <= i; t++)
            {
                for (k = boundary[t] + 1; k <= top[t]; k++)
                    memory[k - 1] = memory[k];

                boundary[t]--;
                top[t]--;
            }

            return 1;
        }
    }

    return 0;
}

/* Push operation */
void add(int i, int item)
{
    if (top[i] == boundary[i + 1] && !stack_full(i))
    {
        printf("   MEMORY FULL - cannot push %d on stack %d\n",
               item, i);
        return;
    }

    memory[++top[i]] = item;
}

/* Pop operation */
void pop_stack(int i)
{
    if (top[i] == boundary[i])
    {
        printf("   stack %d is empty\n", i);
        return;
    }

    printf("   popped %d from stack %d\n", memory[top[i]], i);

    top[i]--;
}

/* Main function */
int main(void)
{
    int i, ch, x;

    printf("Number of stacks (1-%d): ", MAX_STACKS);

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STACKS)
        return 1;

    /* Initialize stack boundaries */
    for (i = 0; i < n; i++)
    {
        boundary[i] = (MEMORY_SIZE / n) * i - 1;
        top[i] = boundary[i];
    }

    boundary[n] = MEMORY_SIZE - 1;

    printf("Initial state:\n");
    show();

    do
    {
        printf("\n1.Push 2.Pop 0.Exit : ");

        if (scanf("%d", &ch) != 1)
            break;

        if (ch == 1)
        {
            printf("stack, item: ");

            if (scanf("%d %d", &i, &x) != 2)
                break;

            if (i < 0 || i >= n)
                continue;

            printf("push %d on stack %d\n", x, i);

            add(i, x);
            show();
        }
        else if (ch == 2)
        {
            printf("stack: ");

            if (scanf("%d", &i) != 1)
                break;

            if (i < 0 || i >= n)
                continue;

            printf("pop from stack %d\n", i);

            pop_stack(i);
            show();
        }

    } while (ch != 0);

    return 0;
}

