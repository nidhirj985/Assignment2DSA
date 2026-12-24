
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 200

char stack[MAX];
int top = -1;

void push(char c) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        exit(1);
    }
    stack[++top] = c;
}

char pop() {
    if (top == -1)
        return '\0';
    return stack[top--];
}

char peek() {
    if (top == -1)
        return '\0';
    return stack[top];
}

int precedence(char c) {
    if (c == '+' || c == '-')
        return 1;
    if (c == '*' || c == '/' || c == '%')
        return 2;
    return 0;
}

void showStack() {
    int i;
    printf("[");
    for (i = 0; i <= top; i++) {
        printf("%c", stack[i]);
        if (i < top)
            printf(" ");
    }
    printf("]");
}

int balanced(char s[]) {
    int i, count = 0;

    for (i = 0; s[i] != '\0'; i++) {
        if (s[i] == '(')
            count++;
        else if (s[i] == ')') {
            count--;
            if (count < 0)
                return 0;
        }
    }
    return count == 0;
}

int valid(char s[]) {
    int i;
    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i]) &&
            !strchr("+-*/%() ", s[i]))
            return 0;
    }
    return 1;
}

void infixToPostfix(char infix[], char postfix[]) {
    int i, j = 0;
    char c;

    top = -1;

    printf("\n-- Infix to Postfix --\n");
    printf("  Token  Operator stack     Postfix so far\n");

    for (i = 0; infix[i] != '\0'; i++) {
        c = infix[i];

        if (isspace((unsigned char)c))
            continue;

        if (isdigit((unsigned char)c)) {
            postfix[j++] = c;
            postfix[j++] = ' ';
        }
        else if (c == '(') {
            push(c);
        }
        else if (c == ')') {
            while (top != -1 && peek() != '(') {
                postfix[j++] = pop();
                postfix[j++] = ' ';
            }
            if (top != -1)
                pop();
        }
        else {
            while (top != -1 && peek() != '(' &&
                   precedence(peek()) >= precedence(c)) {
                postfix[j++] = pop();
                postfix[j++] = ' ';
            }
            push(c);
        }

        postfix[j] = '\0';

        printf("  %-6c ", c);
        showStack();
        printf("   | %s\n", postfix);
    }

    while (top != -1) {
        postfix[j++] = pop();
        postfix[j++] = ' ';
    }

    postfix[j] = '\0';

    printf("  end    ");
    showStack();
    printf("   | %s\n", postfix);
}

void evaluatePostfix(char postfix[]) {
    int st[MAX];
    int t = -1;
    int i, a, b, result = 0;
    char c;

    printf("\n-- Evaluation --\n");
    printf("  Token  Operand stack\n");

    for (i = 0; postfix[i] != '\0'; i++) {
        c = postfix[i];

        if (isspace((unsigned char)c))
            continue;

        if (isdigit((unsigned char)c)) {
            st[++t] = c - '0';
        }
        else {
            if (t < 1) {
                printf("Invalid expression\n");
                return;
            }

            b = st[t--];
            a = st[t--];

            if ((c == '/' || c == '%') && b == 0) {
                printf("Division by zero\n");
                return;
            }

            switch (c) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': result = a / b; break;
                case '%': result = a % b; break;
                default:
                    printf("Invalid operator\n");
                    return;
            }

            st[++t] = result;
        }

        printf("  %-6c [", c);

        {
            int k;
            for (k = 0; k <= t; k++) {
                printf("%d", st[k]);
                if (k < t)
                    printf(" ");
            }
        }

        printf("]\n");
    }

    if (t == 0)
        printf("Result: %d\n", st[t]);
    else
        printf("Invalid expression\n");
}

/* Simple postfix conversion for prefix */
void infixToPostfixSimple(char infix[], char postfix[]) {
    char st[MAX];
    int t = -1, i, j = 0;
    char c;

    for (i = 0; infix[i] != '\0'; i++) {
        c = infix[i];

        if (isspace((unsigned char)c))
            continue;

        if (isdigit((unsigned char)c)) {
            postfix[j++] = c;
            postfix[j++] = ' ';
        }
        else if (c == '(') {
            st[++t] = c;
        }
        else if (c == ')') {
            while (t >= 0 && st[t] != '(') {
                postfix[j++] = st[t--];
                postfix[j++] = ' ';
            }
            if (t >= 0)
                t--;
        }
        else {
            while (t >= 0 && st[t] != '(' &&
                   precedence(st[t]) >= precedence(c)) {
                postfix[j++] = st[t--];
                postfix[j++] = ' ';
            }
            st[++t] = c;
        }
    }

    while (t >= 0) {
        postfix[j++] = st[t--];
        postfix[j++] = ' ';
    }

    postfix[j] = '\0';
}

void reverse(char s[]) {
    int i = 0;
    int j = (int)strlen(s) - 1;
    char temp;

    while (i < j) {
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
        i++;
        j--;
    }
}

void infixToPrefix(char infix[], char prefix[]) {
    char rev[MAX], temp[MAX * 2];
    int i = 0;

    strcpy(rev, infix);
    reverse(rev);

    for (i = 0; rev[i] != '\0'; i++) {
        if (rev[i] == '(')
            rev[i] = ')';
        else if (rev[i] == ')')
            rev[i] = '(';
    }

    infixToPostfixSimple(rev, temp);
    reverse(temp);

    i = 0;
    while (temp[i] == ' ')
        i++;

    strcpy(prefix, temp + i);
}

int main() {
    char infix[MAX];
    char postfix[MAX * 2];
    char prefix[MAX * 2];

    printf("Enter infix expression (blank line to quit): ");

    while (fgets(infix, MAX, stdin) != NULL) {

        if (infix[0] == '\n')
            break;

        infix[strcspn(infix, "\n")] = '\0';

        printf("\nExpression: %s\n", infix);

        if (!valid(infix)) {
            printf("Rejected: invalid character\n");
        }
        else if (!balanced(infix)) {
            printf("Rejected: parentheses are not balanced\n");
        }
        else {
            infixToPostfix(infix, postfix);

            printf("Postfix: %s\n", postfix);

            evaluatePostfix(postfix);

            infixToPrefix(infix, prefix);

            printf("Prefix (bonus): %s\n", prefix);
        }

        printf("\nEnter infix expression (blank line to quit): ");
    }

    return 0;
}

