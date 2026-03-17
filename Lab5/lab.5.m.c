#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

typedef struct Graph {
    int vertices;
    int **adjMatrix;
} Graph;

Graph *createGraph(int vertices) {
    Graph *graph = malloc(sizeof(Graph));
    graph->vertices = vertices;
    graph->adjMatrix = malloc(vertices * sizeof(int *));
    for (int i = 0; i < vertices; i++) {
        graph->adjMatrix[i] = calloc(vertices, sizeof(int));
    }
    return graph;
}

int getNumVertices(Graph *graph) {
    return graph->vertices;
}

int getNumEdges(Graph *graph) {
    int edges = 0;
    for (int i = 0; i < graph->vertices; i++) {
        for (int j = 0; j < graph->vertices; j++) {
            if (graph->adjMatrix[i][j] != 0) {
                edges++;
            }
        }
    }
    return edges;
}

int *getNeighbors(Graph *graph, int v, int *count) {
    int *neighbors = NULL;
    *count = 0;
    for (int i = 0; i < graph->vertices; i++) {
        if (graph->adjMatrix[v][i] != 0) {
            neighbors = realloc(neighbors, (*count + 1) * sizeof(int));
            neighbors[(*count)++] = i;
        }
        
        if (graph->adjMatrix[i][v] != 0 && graph->adjMatrix[v][i] == 0) {
            neighbors = realloc(neighbors, (*count + 1) * sizeof(int));
            neighbors[(*count)++] = i;
        }
    }
    return neighbors;
}

int *getInNeighbors(Graph *graph, int v, int *count) {
    int *inNeighbors = NULL;
    *count = 0;
    for (int i = 0; i < graph->vertices; i++) {
        if (graph->adjMatrix[i][v] != 0) {
            inNeighbors = realloc(inNeighbors, (*count + 1) * sizeof(int));
            inNeighbors[(*count)++] = i;
        }
    }
    return inNeighbors;
}

int *getOutNeighbors(Graph *graph, int v, int *count) {
    int *outNeighbors = NULL;
    *count = 0;
    for (int i = 0; i < graph->vertices; i++) {
        if (graph->adjMatrix[v][i] != 0) {
            outNeighbors = realloc(outNeighbors, (*count + 1) * sizeof(int));
            outNeighbors[(*count)++] = i;
        }
    }
    return outNeighbors;
}

void addUndirectedEdge(Graph *graph, int src, int dest, int weight) {
    graph->adjMatrix[src][dest] = weight;
    graph->adjMatrix[dest][src] = weight;
}

void addDirectedEdge(Graph *graph, int src, int dest, int weight) {
    graph->adjMatrix[src][dest] = weight;
}

bool hasEdge(Graph *graph, int src, int dest) {
    return graph->adjMatrix[src][dest] != 0;
}

void freeGraph(Graph *graph) {
    for (int i = 0; i < graph->vertices; i++) {
        free(graph->adjMatrix[i]);
    }
    free(graph->adjMatrix);
    free(graph);
}

void printMatrix(Graph *graph) {
    printf("Adjacency Matrix:\n");

    printf("    ");
    for (int j = 0; j < graph->vertices; j++) {
        printf("%d ", j);
    }
    printf("\n   ");
    for (int j = 0; j < graph->vertices; j++) {
        printf("--");
    }
    printf("\n");

    for (int i = 0; i < graph->vertices; i++) {
        printf("%d | ", i);
        for (int j = 0; j < graph->vertices; j++) {
            printf("%d ", graph->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

void bellmanFord(Graph *graph, int source) {
    int V = graph->vertices;
    int dist[V];

    // Step 1: Initialize distances from src to all other vertices as INFINITE
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
    }
    dist[source] = 0;

    // Step 2: Relax all edges |V| - 1 times.
    for (int i = 1; i <= V-1; i++) {
        for (int u = 0; u < V; u++) {
            for (int v = 0; v < V; v++) {
                if (graph->adjMatrix[u][v] != 0 && dist[u] != INT_MAX
                    && dist[u] + graph->adjMatrix[u][v] < dist[v])
                    dist[v] = dist[u] + graph->adjMatrix[u][v];
            }
        }
    }

    // Step 3: Check for negative-weight cycles.
    for (int u = 0; u < V; u++) {
        for (int v = 0; v < V; v++) {
            if (graph->adjMatrix[u][v] != 0 && dist[u] != INT_MAX
                && dist[u] + graph->adjMatrix[u][v] < dist[v]) {
                printf("Graph contains a negative weight cycle\n");
                return; // If negative cycle is detected, simply return
            }
        }
    }

    // Print the shortest distance from source to all vertices
    printf("\nVertex Distance from Source\n");
    printf("-----------------------------\n");
    for (int i = 0; i < V; i++) {
        if (dist[i] == INT_MAX) {
            printf("Vertex: %d\tDistance: Unreachable\n", i);
        } else {
            printf("Vertex: %d\tDistance: %d\n", i, dist[i]);
        }
    }
}

int main() {
    Graph *graph = createGraph(5);

    addDirectedEdge(graph, 0, 1, 2);
    addDirectedEdge(graph, 0, 4, 3);
    addDirectedEdge(graph, 1, 2, 1);
    addDirectedEdge(graph, 1, 3, 5);
    addDirectedEdge(graph, 1, 4, 2);
    addDirectedEdge(graph, 2, 3, 4);
    addDirectedEdge(graph, 3, 0, 1);

    /*addUndirectedEdge(graph, 0, 1, 1);
    addUndirectedEdge(graph, 0, 4, 1);
    addUndirectedEdge(graph, 1, 2, 1);
    addUndirectedEdge(graph, 1, 3, 1);
    addUndirectedEdge(graph, 1, 4, 1);
    addUndirectedEdge(graph, 2, 3, 1);
    addUndirectedEdge(graph, 3, 0, 1);*/

    // Check if an edge exists
    printf("Edge between 0 and 1: %s\n", hasEdge(graph, 0, 1) ? "Yes" : "No");
    printf("Edge between 1 and 4: %s\n", hasEdge(graph, 1, 1) ? "Yes" : "No");

    // Get number of vertices
    printf("Number of vertices: %d\n", getNumVertices(graph));

    // Get number of edges
    printf("Number of edges: %d\n", getNumEdges(graph)); // Divide by 2 if Undirected

    // Get neighbors
    int count;
    int *neighbors = getNeighbors(graph, 0, &count);
    printf("Neighbors of vertex 0:");
    for (int i = 0; i < count; i++) {
        printf(" %d", neighbors[i]);
    }
    printf("\n");
    free(neighbors);

    // Get in-neighbors
    int *inNeighbors = getInNeighbors(graph, 0, &count);
    printf("In-neighbors of vertex 0:");
    for (int i = 0; i < count; i++) {
        printf(" %d", inNeighbors[i]);
    }
    printf("\n");
    free(inNeighbors);

    // Get out-neighbors
    int *outNeighbors = getOutNeighbors(graph, 0, &count);
    printf("Out-neighbors of vertex 0:");
    for (int i = 0; i < count; i++) {
        printf(" %d", outNeighbors[i]);
    }
    printf("\n");
    free(outNeighbors);

    // Print the adjacency matrix
    printMatrix(graph);

    bellmanFord(graph, 0);

    // Free the graph when done
    freeGraph(graph);

    return 0;
}