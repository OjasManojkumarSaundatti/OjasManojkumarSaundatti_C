#include <stdio.h>
#include <stdlib.h> // Essential for malloc and free

// --- Data Structures ---

// Node for the doubly linked list
typedef struct Node
{
    int value;
    struct Node *next;
    struct Node *prev;
} Node;

// Structure to encapsulate the entire stack's state
typedef struct Stack
{
    Node *firstNode;  // Points to the bottom of the stack (first node in the list)
    Node *lastNode; // Points to the top of the stack (last node in the list)
} Stack;

// --- Function Prototypes ---

void initStack(Stack *s);
int push(Stack *s, int v);
int pop(Stack *s, int *v_out);
int peek(Stack *s, int *v_out);
int isEmpty(Stack *s);
void printStack(Stack *s);
void destroyStack(Stack *s);

// --- Stack Operations ---

/**
 * Initializes a stack structure.
 * @param s A pointer to the Stack structure to initialize.
 */
void initStack(Stack *s)
{
    s->firstNode = NULL;
    s->lastNode = NULL;
}

/**
 * Adds an element to the top of the stack (end of the list).
 * @param s A pointer to the Stack structure.
 * @param v The integer value to push.
 * @return 1 on success, 0 on memory allocation failure.
 */
int push(Stack *s, int v)
{
    Node *n = (Node *)malloc(sizeof(Node));
    if (n == NULL)
    {
        fprintf(stderr, "Failed to create node while pushing. Out of memory!\n");
        return 0; // Failure
    }

    n->value = v;
    n->next = NULL;
    n->prev = NULL;

    if (s->firstNode == NULL) // Stack is empty
    {
        s->firstNode = n;
        s->lastNode = n;
    }
    else // Stack is not empty
    {
        n->prev = s->lastNode;
        s->lastNode->next = n;
        s->lastNode = n;
    }
    return 1; // Success
}

/**
 * Removes and returns the top element of the stack.
 * @param s A pointer to the Stack structure.
 * @param v_out A pointer to an integer where the popped value will be stored.
 * @return 1 on success, 0 if the stack is empty.
 */
int pop(Stack *s, int *v_out)
{
    if (s->lastNode != NULL)
    {
        *v_out = s->lastNode->value; // Store the value
        Node *n = s->lastNode;

        s->lastNode = s->lastNode->prev; // Move 'last' one step back

        if (s->lastNode != NULL)
            s->lastNode->next = NULL; // New 'last' must point 'next' to NULL
        else
            s->firstNode = NULL; // Stack is now empty
            
        free(n); // Free the removed node
        return 1; // Success
    }
    else
    {
        printf("Stack is Empty!!!\n");
        return 0; // Failure
    }
}

/**
 * Looks at the top element without removing it.
 * @param s A pointer to the Stack structure.
 * @param v_out A pointer to an integer where the top value will be stored.
 * @return 1 on success, 0 if the stack is empty.
 */
int peek(Stack *s, int *v_out)
{
    if (s->lastNode != NULL)
    {
        *v_out = s->lastNode->value;
        return 1;
    }
    return 0;
}

/**
 * Checks if the stack is empty.
 * @param s A pointer to the Stack structure.
 * @return 1 if empty, 0 otherwise.
 */
int isEmpty(Stack *s)
{
    return s->firstNode == NULL;
}

/**
 * Prints the current state of the stack from bottom to top.
 * @param s A pointer to the Stack structure.
 */
void printStack(Stack *s)
{
    if (s->firstNode)
    {
        Node *n = s->firstNode;
        while(n != NULL)
        {
            printf("%d\n", n->value);
            n = n->next;
        }
    }
    else
    {
        printf("The stack is currently empty.\n");
    }
}

/**
 * Frees all dynamically allocated memory (nodes) for the stack.
 * Must be called when the stack is no longer needed to prevent memory leaks.
 * @param s A pointer to the Stack structure.
 */
void destroyStack(Stack *s)
{
    Node *current = s->firstNode;
    Node *next_node;
    
    while (current != NULL)
    {
        next_node = current->next;
        free(current);
        current = next_node;
    }
    s->firstNode = NULL;
    s->lastNode = NULL;
    printf("Stack memory cleared.\n");
}

// --- Main Program ---

int main()
{
    Stack my_stack;
    initStack(&my_stack);
    int popped_value;
    int peek_value;

    printf("--- Initial Tests ---\n");
    if (!pop(&my_stack, &popped_value)) {
        // Output already handled inside pop()
        printf("Trying to pop a value from a Empty Stack");
    }

    // Use the return value of push to confirm success
    if (push(&my_stack, 10)) printf("Pushed 10 successfully.\n");
    if (push(&my_stack, 20)) printf("Pushed 20 successfully.\n");
    if (push(&my_stack, 30)) printf("Pushed 30 successfully.\n");

    printf("\n--- Pop Operations ---\n");
    if (pop(&my_stack, &popped_value)) printf("The popped number is %d\n", popped_value); // 30
    if (pop(&my_stack, &popped_value)) printf("The popped number is %d\n", popped_value); // 20
    if (pop(&my_stack, &popped_value)) printf("The popped number is %d\n", popped_value); // 10
    
    printf("\n--- Stack Rebuild and Peek ---\n");
    push(&my_stack, 40);
    push(&my_stack, 50);
    push(&my_stack, 70);
    push(&my_stack, 80); // New top

    if (peek(&my_stack, &peek_value)) {
        printf("Peek: The top value is %d (not removed).\n", peek_value);
    }

    printf("\n--- Current Stack (Bottom to Top) ---\n");
    printStack(&my_stack);

    printf("\n--- Cleanup ---\n");
    // CRITICAL: Free all allocated memory before the program exits
    destroyStack(&my_stack);

    return 0;
}