#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define V 5

// Finds vertex with minimum key value not yet in MST
int minKey(int key[], bool mstSet[]) {
    int min = INT_MAX, min_index = -1;
    for (int v = 0; v < V; v++) {
        if (!mstSet[v] && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

// Prints the constructed MST
void printMST(int parent[], int graph[V][V]) {
    printf("Edge   Weight\n");
    for (int i = 1; i < V; i++) {
        printf("%d - %d    %d \n", parent[i], i, graph[i][parent[i]]);
    }
}

// Prim's algorithm to find MST from adjacency matrix
void primMST(int graph[V][V]) {
    int parent[V], key[V];
    bool mstSet[V];
    
    // Initialize: all keys as INFINITE, mstSet as false
    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        mstSet[i] = false;
    }
    
    // Start with first vertex
    key[0] = 0;
    parent[0] = -1;
    
    // Build MST with V vertices
    for (int count = 0; count < V; count++) {
        // Pick minimum key vertex not yet in MST
        int u = minKey(key, mstSet);
        mstSet[u] = true;
        
        // Update key and parent of adjacent vertices
        for (int v = 0; v < V; v++) {
            // Update if: edge exists, v not in MST, weight < current key
            if (graph[u][v] && !mstSet[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }
    
    printMST(parent, graph);
}

int main() {
    /* Example graph:
       (0)--(1)
        |  /  \
       2| 6/   \8
        | /     \
       (2)------(3)
        \     /
        4\   /5
          \ /
           (4)
    */
    int graph[V][V] = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };
    
    printf("Prim's Algorithm - Minimum Spanning Tree:\n");
    primMST(graph);
    return 0;
}