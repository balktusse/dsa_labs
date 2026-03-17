#include <stdio.h>
#include <stdlib.h>

// Definierar en nod i kön
typedef struct Node {
    int key; // Nyckelvärdet för noden
    struct Node *next; // Pekare till nästa nod i kön
} Node;

// Definierar en köstruktur
typedef struct Queue {
    Node *front; // Pekare till det första elementet i kön
    Node *rear; // Pekare till det sista elementet i kön
} Queue;

// Kontrollerar om kön är tom
int isEmpty(Queue *queue) {
    return (queue->front == NULL); // Returnerar 1 om kön är tom, annars 0
}

// Lägger till ett element i slutet av kön
void enQueue(Queue *queue, int val) {
    Node *node = malloc(sizeof(Node)); // Allokerar minne för en ny nod
    if (!node) {
        return;
    }
    node->key = val; // Sätter nodens nyckelvärde
    node->next = NULL; // Nodens nästa pekare sätts till NULL
    if (isEmpty(queue)) {
        queue->front = node; // Om kön är tom sätts både front och rear till den nya noden
        queue->rear = node;
    } else {
        queue->rear->next = node; // Annars läggs den nya noden till i slutet och rear uppdateras
        queue->rear = node;
    }
}

// Tar bort ett element från början av kön
void deQueue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return;
    }
    Node *frontNode = queue->front; // Sparar den första noden
    queue->front = queue->front->next; // Uppdaterar front till nästa nod
    if (queue->front == NULL) {
        queue->rear = NULL; // Om kön blir tom efter borttagningen, sätt även rear till NULL
    }
    printf("deQueued element: %d\n", frontNode->key); // Skriver ut det borttagna elementets nyckel
    free(frontNode); // Frigör minnet för den borttagna noden
}

// Skriver ut innehållet i kön
void printQueue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return; // Ändrad från return 1; till return; eftersom funktionen förväntas vara void
    }
    printf("Queue contents: ");
    Node *current = queue->front;
    while (current != NULL) {
        printf("%d ", current->key); // Skriver ut varje elements nyckel
        current = current->next; // Går vidare till nästa element
    }
    printf("\n");
}

// Funktion för att skapa och initialisera en ny kö
Queue *createQueue() {
    Queue *queue = malloc(sizeof(Queue));
    if (!queue) {
        printf("Could not allocate memory for queue!");
        exit(EXIT_FAILURE);
    }
    queue->front = NULL;
    queue->rear = NULL;
    return queue;
}

// Frigör minnet som använts av kön
void freeQueue(Queue *queue) {
    while (!isEmpty(queue)) {
        deQueue(queue); // Tar bort varje element från kön och frigör dess minne
    }
    
    free(queue);
}

int main() {
    Queue *queue = createQueue(); // Skapar och initialiserar en ny kö

    // Lägger till element i kön
    enQueue(queue, 1);
    enQueue(queue, 9);
    enQueue(queue, 6);
    enQueue(queue, 3);
    enQueue(queue, 1);
    enQueue(queue, 2);
    enQueue(queue, 1);
    enQueue(queue, 1);
    enQueue(queue, 1);
    enQueue(queue, 6);
    enQueue(queue, 5);
    enQueue(queue, 8);

    printQueue(queue); // Skriver ut kön

    deQueue(queue); // Tar bort ett element från kön

    printQueue(queue); // Skriver ut kön igen

    freeQueue(queue); // Frigör minnet använt av kön

    return 0;
}