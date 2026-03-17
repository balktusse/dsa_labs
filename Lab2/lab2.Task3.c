#include <stdio.h>
#include <stdlib.h>

// Definition av en nod i stacken
typedef struct Node {
    int key; // Värdet (nyckeln) lagrad i noden
    struct Node *next; // Pekare till nästa nod i stacken
} Node;

// Definition av stack-strukturen
typedef struct Stack {
    Node *top; // Pekare till toppnoden i stacken
} Stack;

// Funktion för att kontrollera om stacken är tom
int isEmpty(Stack *stack) {
    return (stack->top == NULL); // Returnerar 1 om stacken är tom, annars 0
}

// Funktion för att lägga till ett element i stacken
void push(Stack *stack, int val) {
    Node *node = malloc(sizeof(Node)); // Allokerar minne för en ny nod
    if (!node) {
        return;
    }
    node->key = val; // Sätter nodens nyckelvärde
    node->next = stack->top; // Länkar den nya noden med den tidigare toppnoden
    stack->top = node; // Uppdaterar toppnoden till den nya noden
}

// Funktion för att ta bort ett element från stacken
void pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty!\n");
        return;
    }
    Node *topNode = stack->top; // Sparar den nuvarande toppnoden
    stack->top = stack->top->next; // Uppdaterar toppnoden till nästa nod
    printf("Popped element: %d\n", topNode->key); // Skriver ut det borttagna elementet
    free(topNode); // Frigör minnet för den borttagna noden
}

// Funktion för att skriva ut innehållet i stacken
void printStack(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack contents: ");
    Node *current = stack->top;
    while (current != NULL) {
        printf("%d ", current->key); // Skriver ut nyckelvärdet för varje nod
        current = current->next; // Går till nästa nod
    }
    printf("\n");
}

// Funktion för att allokera minne för en ny stack och initialiserar dess topp pekare till NULL.
Stack *createStack() {
    Stack *stack = malloc(sizeof(Stack));
    if (!stack) {
        printf("Could not allocate memory for stack!");
        exit(EXIT_FAILURE);
    }
    stack->top = NULL; // Initialiserar toppen av stacken till NULL.
    return stack; // Returnerar pekaren till den nyligen allokerade och initialiserade stacken.
}

// Funktion för att frigöra allt minne som använts av stacken
void freeStack(Stack *stack) {
    while (!isEmpty(stack)) {
        pop(stack); // Tar bort varje nod från stacken och frigör dess minne
    }

    free(stack);
}

int main() {
    Stack *stack = createStack();

    // Lägger till element i stacken
    push(stack, 3);
    push(stack, 1);
    push(stack, 5);
    push(stack, 10);
    push(stack, 8);
    push(stack, 7);

    // Skriver ut stackens innehåll
    printStack(stack);

    // Tar bort topp-elementet från stacken
    pop(stack);

    // Skriver ut stackens innehåll igen
    printStack(stack);

    // Frigör allt minne som använts av stacken
    freeStack(stack);

    return 0;
}