#include <stdio.h>
#include <string.h>
#define MAX 1000
char stack[MAX];
int top = -1; 
void push(char c) {
    stack[++top] = c;
} 
char pop() {
    return stack[top--];
} 
int isMatchingPair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
} 
int isBalanced(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        char ch = str[i];
        // Push opening brackets
        if (ch == '(' || ch == '{' || ch == '[') {
            push(ch);
        }
        // Check closing brackets
        else if (ch == ')' || ch == '}' || ch == ']') {
            if (top == -1) return 0;  // No matching opening bracket
            char open = pop();
            if (!isMatchingPair(open, ch)) return 0;
        }
    }
    return top == -1;  // Stack must be empty
}
int main() {
    char input[MAX];
    printf("Enter expression: ");
    scanf("%s", input);
    if (isBalanced(input))
        printf("Balanced");
    else
        printf("Not Balanced");
    return 0;
}


 
