#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct AdjListNode {
    int key;
    struct AdjListNode *next;
} AdjListNode;

typedef struct AdjList {
    AdjListNode *head;
} AdjList;

typedef struct Graph {
    int vertices;
    AdjList *array;
} Graph;

AdjListNode *newAdjListNode(int key) {
    AdjListNode *newNode = malloc(sizeof(AdjListNode));
    newNode->key = key;
    newNode->next = NULL;
    return newNode;
}

Graph *createGraph(int vertices) {
    Graph *graph = malloc(sizeof(Graph));
    graph->vertices = vertices;
    graph->array = malloc(vertices * sizeof(AdjList));

    for (int i = 0; i < vertices; ++i) {
        graph->array[i].head = NULL;
    }

    return graph;
}

void addUndirectedEdge(Graph *graph, int src, int key) {
    AdjListNode *newNode = newAdjListNode(key);
    newNode->next = graph->array[src].head;
    graph->array[src].head = newNode;

    newNode = newAdjListNode(src);
    newNode->next = graph->array[key].head;
    graph->array[key].head = newNode;
}

void addDirectedEdge(Graph *graph, int src, int key) {
    AdjListNode *newNode = newAdjListNode(key);
    newNode->next = graph->array[src].head;
    graph->array[src].head = newNode;
}

bool hasEdge(Graph *graph, int v1, int v2) {
    AdjListNode *temp = graph->array[v1].head;
    while (temp != NULL) {
        if (temp->key == v2)
            return true;
        temp = temp->next;
    }
    return false;
}

int getNumVertices(Graph *graph) {
    return graph->vertices;
}

int getNumEdges(Graph *graph) {
    int edge_count = 0;
    for (int v = 0; v < graph->vertices; ++v) {
        AdjListNode *temp = graph->array[v].head;
        while (temp) {
            edge_count++;
            temp = temp->next;
        }
    }
    return edge_count;
}

AdjListNode *getInNeighbors(Graph *graph, int vertex) {
    // To get in-neighbors we need to check all vertices' adjacency lists
    AdjListNode *in_neighbors = NULL;
    AdjListNode *last = NULL;
    
    for (int i = 0; i < graph->vertices; ++i) {
        AdjListNode *temp = graph->array[i].head;
        while (temp) {
            if (temp->key == vertex) {
                AdjListNode *new_node = newAdjListNode(i);
                if (last) {
                    last->next = new_node;
                } else {
                    in_neighbors = new_node;
                }
                last = new_node;
                break;
            }
            temp = temp->next;
        }
    }
    
    return in_neighbors; // return the list of in-neighbors
}

AdjListNode *getOutNeighbors(Graph *graph, int vertex) {
    return graph->array[vertex].head; // the out-neighbors are the same as the neighbors for directed graph
}

AdjListNode *getNeighbors(Graph *graph, int vertex) {
    AdjListNode *inNeighbors = getInNeighbors(graph, vertex);
    AdjListNode *outNeighbors = getOutNeighbors(graph, vertex);

    if (!inNeighbors) return outNeighbors;
    if (!outNeighbors) return inNeighbors;

    AdjListNode *lastInNeighbor = inNeighbors;
    while (lastInNeighbor->next) {
        lastInNeighbor = lastInNeighbor->next;
    }

    lastInNeighbor->next = outNeighbors;

    return inNeighbors;
}

void freeGraph(Graph *graph) {
    if (graph == NULL) return;

    // Free each adjacency list
    for (int i = 0; i < graph->vertices; ++i) {
        AdjListNode *current = graph->array[i].head;
        while (current != NULL) {
            AdjListNode *temp = current;
            current = current->next;
            free(temp);
        }
    }

    // Free the array of adjacency lists
    free(graph->array);

    // Finally, free the graph structure itself
    free(graph);
}

// Define the structures and functions as previously given
int main() {
    // Create a graph with 5 vertices
    Graph *graph = createGraph(5);

    // Add some edges
    addDirectedEdge(graph, 0, 1);
    addDirectedEdge(graph, 0, 4);
    addDirectedEdge(graph, 1, 2);
    addDirectedEdge(graph, 1, 3);
    addDirectedEdge(graph, 1, 4);
    addDirectedEdge(graph, 2, 3);
    addDirectedEdge(graph, 3, 4);

    /*addUndirectedEdge(graph, 0, 1);
    addUndirectedEdge(graph, 0, 4);
    addUndirectedEdge(graph, 1, 2);
    addUndirectedEdge(graph, 1, 3);
    addUndirectedEdge(graph, 1, 4);
    addUndirectedEdge(graph, 2, 3);
    addUndirectedEdge(graph, 3, 4);*/

    // Test getNumVertices
    printf("Number of vertices: %d\n", getNumVertices(graph));

    // Test getNumEdges
    printf("Number of edges: %d\n", getNumEdges(graph));

    // Test getNeighbors
    AdjListNode *neighbors = getNeighbors(graph, 3);
    printf("Neighbors of vertex 3: ");
    while (neighbors) {
        printf("%d ", neighbors->key);
        neighbors = neighbors->next;
    }
    printf("\n");

    // Test getInNeighbors
    AdjListNode *in_neighbors = getInNeighbors(graph, 3);
    printf("In-neighbors of vertex 3: ");
    while (in_neighbors) {
        printf("%d ", in_neighbors->key);
        in_neighbors = in_neighbors->next;
    }
    printf("\n");

    // Test getOutNeighbors
    AdjListNode *out_neighbors = getOutNeighbors(graph, 3);
    printf("Out-neighbors of vertex 3: ");
    while (out_neighbors) {
        printf("%d ", out_neighbors->key);
        out_neighbors = out_neighbors->next;
    }
    printf("\n");

    // Test hasEdge
    printf("Does an edge exist between vertex 1 and 4: %s\n", hasEdge(graph, 1, 4) ? "Yes" : "No");
    printf("Does an edge exist between vertex 0 and 2: %s\n", hasEdge(graph, 0, 2) ? "Yes" : "No");

    freeGraph(graph);

    return 0;
}