#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Stack structure
typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

// Initialize stack
void initStack(Stack *s) {
    s->top = -1;
}

// Check if stack is empty
int isEmpty(Stack *s) {
    return s->top == -1;
}

// Check if stack is full
int isFull(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

// Push element onto stack
void push(Stack *s, char ch) {
    if (isFull(s)) {
        printf("Stack overflow!\n");
        return;
    }
    s->data[++s->top] = ch;
}

// Pop element from stack
char pop(Stack *s) {
    if (isEmpty(s)) {
        return '\0';
    }
    return s->data[s->top--];
}

// Get top element without removing it
char peek(Stack *s) {
    if (isEmpty(s)) {
        return '\0';
    }
    return s->data[s->top];
}

// Check if character is opening bracket
int isOpeningBracket(char ch) {
    return (ch == '(' || ch == '[' || ch == '{');
}

// Check if character is closing bracket
int isClosingBracket(char ch) {
    return (ch == ')' || ch == ']' || ch == '}');
}

// Check if opening and closing brackets match
int isMatchingPair(char opening, char closing) {
    return ((opening == '(' && closing == ')') ||
            (opening == '[' && closing == ']') ||
            (opening == '{' && closing == '}'));
}

// Function to check if parentheses are balanced
int areParenthesesBalanced(char *expression) {
    Stack s;
    initStack(&s);
    
    int length = strlen(expression);
    
    for (int i = 0; i < length; i++) {
        char ch = expression[i];
        
        // If it's an opening bracket, push it onto stack
        if (isOpeningBracket(ch)) {
            push(&s, ch);
        }
        // If it's a closing bracket
        else if (isClosingBracket(ch)) {
            // Stack is empty, no matching opening bracket
            if (isEmpty(&s)) {
                return 0;
            }
            
            // Check if the closing bracket matches the last opening bracket
            char lastOpening = pop(&s);
            if (!isMatchingPair(lastOpening, ch)) {
                return 0;
            }
        }
    }
    
    // Expression is balanced if stack is empty
    return isEmpty(&s);
}

int main() {
    char expression[MAX_SIZE];
    
    printf("=== Parenthesis Checker ===\n");
    printf("Enter an expression with parentheses: ");
    fgets(expression, sizeof(expression), stdin);
    
    // Remove newline character if present
    int len = strlen(expression);
    if (len > 0 && expression[len - 1] == '\n') {
        expression[len - 1] = '\0';
    }
    
    if (areParenthesesBalanced(expression)) {
        printf("The parentheses are BALANCED.\n");
    } else {
        printf("The parentheses are NOT BALANCED.\n");
    }
    
    // Test cases
    printf("\n=== Test Cases ===\n");
    char *testCases[] = {
        "()",
        "()[]{}", 
        "([{}])",
        "((()))",
        "([)]",
        "(((",
        ")))",
        "{[()]}",
        ""
    };
    
    int numTests = sizeof(testCases) / sizeof(testCases[0]);
    
    for (int i = 0; i < numTests; i++) {
        printf("Expression: \"%s\" -> ", testCases[i]);
        if (areParenthesesBalanced(testCases[i])) {
            printf("BALANCED\n");
        } else {
            printf("NOT BALANCED\n");
        }
    }
    
    return 0;
}