#include <stdio.h>
#include <ctype.h>
 
#define MAX 100
 
int stack[MAX];
int top = -1;
 
void push(int x) {
    stack[++top] = x;
}
 
int pop() {
    return stack[top--];
}
 
int main() {
    char expr[MAX];
    printf("Enter postfix expression: ");
    fgets(expr, MAX, stdin);
 
    for (int i = 0; expr[i] != '\0'; i++) {
        if (isdigit(expr[i])) {
            // Convert char digit to integer
            push(expr[i] - '0');
        }
        else if (expr[i] == '+' || expr[i] == '-' ||
                 expr[i] == '*' || expr[i] == '/') {
 
            int a = pop();
            int b = pop();
 
            switch (expr[i]) {
                case '+': push(b + a); break;
                case '-': push(b - a); break;
                case '*': push(b * a); break;
                case '/': push(b / a); break;
            }
        }
    }
 
    printf("Result = %d", pop());
    return 0;
}
