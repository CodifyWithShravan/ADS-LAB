#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
// Character Stack (for Infix to Postfix)
typedef struct {
int top;
unsigned capacity;
char* array;
} Stack;
Stack* createStack(unsigned capacity) {
Stack* stack = malloc(sizeof(Stack));
stack->capacity = capacity;
stack->top = -1;
stack->array = malloc(stack->capacity * sizeof(char));
return stack;
}
int isEmpty(Stack* stack) { return stack->top == -1; }
char peek(Stack* stack) { return stack->array[stack->top]; }
char pop(Stack* stack) { return stack->array[stack->top--]; }
void push(Stack* stack, char op) { stack->array[++stack->top] = op; }
// Integer Stack (for Postfix Evaluation)
typedef struct {
int top;
unsigned capacity;
int* array;
} IntStack;
IntStack* createIntStack(unsigned capacity) {
IntStack* stack = malloc(sizeof(IntStack));
stack->capacity = capacity;
stack->top = -1;
stack->array = malloc(stack->capacity * sizeof(int));
return stack;
}
int isEmptyInt(IntStack* stack) { return stack->top == -1; }
int popInt(IntStack* stack) { return stack->array[stack->top--]; }
void pushInt(IntStack* stack, int op) { stack->array[++stack->top] = op; }
// Returns operator precedence
int precedence(char op) {
switch (op) {
case '+':
case '-': return 1;
case '*':
case '/': return 2;
case '^': return 3;
}
return -1;
}
// Converts infix to postfix
void infixToPostfix(char* infix) {
int i, k;
int len = strlen(infix);
Stack* stack = createStack(len);
char postfix[len + 1];
for (i = 0, k = -1; i < len; ++i) {
// Operand - add to output
if (isalnum(infix[i])) {
postfix[++k] = infix[i];
}
// '(' - push to stack
else if (infix[i] == '(') {
push(stack, infix[i]);
}
// ')' - pop until '(' found
else if (infix[i] == ')') {
while (!isEmpty(stack) && peek(stack) != '(')
postfix[++k] = pop(stack);
pop(stack);
}
// Operator - pop higher/equal precedence, then push
else {
while (!isEmpty(stack) && precedence(infix[i]) <= precedence(peek(stack)))
postfix[++k] = pop(stack);
push(stack, infix[i]);
}
}
// Pop remaining operators
while (!isEmpty(stack))
postfix[++k] = pop(stack);
postfix[++k] = '\0';
printf("Postfix: %s\n", postfix);
free(stack->array);
free(stack);
}
// Evaluates postfix expression (single-digit operands)
int evaluatePostfix(char* postfix) {
int len = strlen(postfix);
IntStack* stack = createIntStack(len);
for (int i = 0; i < len; ++i) {
// Digit - push to stack
if (isdigit(postfix[i])) {
pushInt(stack, postfix[i] - '0');
}
// Operator - pop two operands, operate, push result
else {
int val2 = popInt(stack);
int val1 = popInt(stack);
switch (postfix[i]) {
case '+': pushInt(stack, val1 + val2); break;
case '-': pushInt(stack, val1 - val2); break;
case '*': pushInt(stack, val1 * val2); break;
case '/': pushInt(stack, val1 / val2); break;
case '^': pushInt(stack, (int)pow(val1, val2)); break;
}
}
}
int result = popInt(stack);
free(stack->array);
free(stack);
return result;
}
int main() {
char infix[] = "a+b*(c^d-e)";
printf("--- Infix to Postfix ---\n");
printf("Infix:   %s\n", infix);
infixToPostfix(infix);
printf("\n");
char postfix[] = "231*+9-";
printf("--- Postfix Evaluation ---\n");
printf("Postfix: %s\n", postfix);
int result = evaluatePostfix(postfix);
printf("Result:  %d\n", result);
return 0;
}