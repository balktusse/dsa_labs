#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Definierar strukturen för en nod i en dubbellänkad lista.
typedef struct Node {
    int key; // Värdet (nyckeln) lagrad i noden
    struct Node *next; // Pekare till nästa nod i listan
    struct Node *prev; // Pekare till föregående nod i listan
} Node;

// Definierar strukturen för listan, som innehåller en vaktnod.
typedef struct List {
    Node *sentinel; // Pekare till vaktnoden som fungerar som listans start och slut
} List;

// Kontrollerar om listan är tom (endast vaktnoden är kvar)
int isEmpty(List *list) {
    return (list->sentinel->next == list->sentinel && list->sentinel->prev == list->sentinel); // Returnerar 1 om kön är tom, annars 0
}

// Lägger till ett element i listan
void insert(List *list, int val) {
    Node *node = malloc(sizeof(Node)); // Allokerar minne för den nya noden
    if (!node) { // Kontrollerar om minnesallokeringen lyckades
        return;
    }
    node->key = val; // Sätter värdet på den nya noden
    // Ställer in pekare så att den nya noden läggs till efter vaktnoden
    node->next = list->sentinel;
    node->prev = list->sentinel->prev;
    list->sentinel->prev->next = node;
    list->sentinel->prev = node;
}

// Söker i listan efter en nyckel
Node *search(List *list, int key) {
    if (isEmpty(list)) {
        printf("List is empty!\n");
        return NULL;
    }

    Node *current = list->sentinel->next; // Börjar sökningen från listans första element (efter vaktnoden)
    while (current != list->sentinel) { // Fortsätter tills vi kommer tillbaka till vaktnoden
        if (current->key == key) { // Nyckeln hittades
            return current;
        }
        current = current->next;
    }

    printf("Key %d not found in the list.\n", key); // Nyckeln hittades inte
    return NULL;
}

// Tar bort en nod från listan
void deleteNode(List *list, Node *node) {
    if (isEmpty(list) || node == NULL) {
        printf("List is empty or node is NULL!\n");
        return;
    }

    // Justerar pekarna för att ta bort noden från listan
    node->prev->next = node->next;
    node->next->prev = node->prev;

    free(node); // Frigör minnet som används av noden
}

// Skriver ut listans innehåll
void printList(List *list) {
    if (isEmpty(list)) {
        printf("List is empty!\n");
        return;
    }

    printf("List contents: ");
    Node *current = list->sentinel->next; // Börjar från listans första element (efter vaktnoden)
    while (current != list->sentinel) { // Går igenom listan tills vi når vaktnoden igen
        printf("%d ", current->key);
        current = current->next;
    }
    printf("\n");
}

// Hittar och returnerar det största värdet i listan
int maximum(List *list) {
    if (isEmpty(list)) {
        printf("List is empty!\n");
        return INT_MIN;
    }

    int max = INT_MIN; // Initialiserar max till det lägsta möjliga värdet
    Node *current = list->sentinel->next; // Börjar från listans första element
    while (current != list->sentinel) { // Itererar genom listan
        if (current->key > max) {
            max = current->key; // Uppdaterar max om ett större värde hittas
        }
        current = current->next;
    }

    return max;
}

// Hittar och returnerar det minsta värdet i listan
int minimum(List *list) {
    if (isEmpty(list)) {
        printf("List is empty!\n");
        return INT_MAX;
    }

    int min = INT_MAX; // Initialiserar min till det högsta möjliga värdet
    Node *current = list->sentinel->next; // Börjar från listans första element
    while (current != list->sentinel) { // Itererar genom listan
        if (current->key < min) {
            min = current->key; // Uppdaterar min om ett mindre värde hittas
        }
        current = current->next;
    }

    return min;
}

// Hittar nästa större element än den givna noden
Node *successor(List *list, Node *node) {
    if (isEmpty(list) || node == NULL) {
        printf("List is empty or node is NULL!\n");
        return NULL;
    }

    Node *successorNode = NULL;
    Node *current = list->sentinel->next; // Börjar sökningen från listans första element

    // Itererar genom listan för att hitta den minsta nyckeln som är större än den givna nodens nyckel
    while (current != list->sentinel) {
        if (current->key > node->key && (successorNode == NULL || current->key < successorNode->key)) {
            successorNode = current;
        }
        current = current->next;
    }

    return successorNode; // Returnerar efterföljaren om den hittas, annars NULL
}

// Hittar nästa mindre element än den givna noden
Node *predecessor(List *list, Node *node) {
    if (isEmpty(list) || node == NULL) {
        printf("List is empty or node is NULL!\n");
        return NULL;
    }

    Node *predecessorNode = NULL;
    Node *current = list->sentinel->next; // Börjar sökningen från listans första element

    // Itererar genom listan för att hitta det största värdet som är mindre än den givna nodens värde
    while (current != list->sentinel) {
        if (current->key < node->key && (predecessorNode == NULL || current->key > predecessorNode->key)) {
            predecessorNode = current;
        }
        current = current->next;
    }

    return predecessorNode; // Returnerar föregångaren om den hittas, annars NULL
}

// Skriver ut föregångarens nyckel för den givna noden
void printPredecessor(List *list, Node *node) {
    if (node == NULL) {
        printf("Invalid node.\n");
        return;
    }

    Node *predecessorNode = predecessor(list, node);

    printf("Node %d:\n", node->key);

    if (predecessorNode != NULL) {
        printf("Predecessor: %d\n", predecessorNode->key); // Skriver ut föregångarens nyckel
    } else {
        printf("No predecessor (minimum node).\n"); // Inget föregående element finns (noden är minimum)
    }
}

// Skriver ut efterföljarens nyckel för den givna noden
void printSuccessor(List *list, Node *node) {
    if (node == NULL) {
        printf("Invalid node.\n");
        return;
    }

    Node *successorNode = successor(list, node);

    printf("Node %d:\n", node->key);

    if (successorNode != NULL) {
        printf("Successor: %d\n", successorNode->key); // Skriver ut efterföljarens nyckel
    } else {
        printf("No successor (maximum node).\n"); // Inget efterföljande element finns (noden är maximum)
    }
}

// Funktion för att skapa en ny lista
List *createList() {
    List *list = malloc(sizeof(List)); // Allokerar minne för liststrukturen
    if (!list) {
        printf("Could not allocate memory for list!");
        exit(EXIT_FAILURE);
    }
    list->sentinel = malloc(sizeof(Node)); // Allokerar minne för vaktnoden
    if (!list->sentinel) {
        printf("Could not allocate memory for sentinel!");
        exit(EXIT_FAILURE);
    }
    list->sentinel->next = list->sentinel;
    list->sentinel->prev = list->sentinel;
    return list;
}

// Frigör minnet som använts av listan
void freeList(List *list) {
    Node *current = list->sentinel->next; // Börjar från listans första element

    // Går igenom listan och frigör varje nod
    while (current != list->sentinel) {
        Node *next = current->next;
        free(current);
        current = next;
    }

    free(list->sentinel); // Frigör minnet för vaktnoden
    free(list); // Frigör minnet för liststrukturen
}

int main() {
    // Skapar och initialiserar två listor, L1 och L2, med deras vaktnoder
    List *L1 = createList();
    List *L2 = createList();

    // Lägger till element i listorna och utför olika operationer såsom att hitta maximala och minimala värden
    insert(L1, 3);
    insert(L1, 1);
    insert(L1, 5);
    insert(L1, 10);
    insert(L1, 8);
    insert(L1, 7);

    insert(L2, 5);
    insert(L2, 2);
    insert(L2, 9);
    insert(L2, 6);
    insert(L2, 1);
    insert(L2, 2);

    printf("Maximum value in L1: %d\n", maximum(L1));
    printf("Minimum value in L1: %d\n", minimum(L1));
    printf("Maximum value in L2: %d\n", maximum(L2));
    printf("Minimum value in L2: %d\n", minimum(L2));

    // Skriver ut föregångare och efterföljare för specifika noder baserat på vissa sökkriterier

    if (search(L1, 5) != NULL) {
        printPredecessor(L1, search(L1, 5));
        printSuccessor(L1, search(L1, 5));
    }

    if (search(L2, 9) != NULL) {
        printPredecessor(L2, search(L2, 9));
        printSuccessor(L2, search(L2, 9));
    }

    if (search(L1, maximum(L1)) != NULL) {
        printPredecessor(L1, search(L1, maximum(L1)));
    }

    if (search(L2, minimum(L2)) != NULL) {
        printSuccessor(L2, search(L2, minimum(L2)));
    }

    // Frigör slutligen allt allokerat minne för att undvika minnesläckor
    freeList(L1);
    freeList(L2);

    return 0;
}