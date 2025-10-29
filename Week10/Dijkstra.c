#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define V 9

// Finds vertex with minimum distance not yet processed
int minDistance(int dist[], bool sptSet[]) {
    int min = INT_MAX, min_index = -1;
    for (int v = 0; v < V; v++) {
        if (!sptSet[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Prints shortest distances from source
void printSolution(int dist[]) {
    printf("Vertex \t\t Distance from Source\n");
    for (int i = 0; i < V; i++) {
        printf("%d \t\t %d\n", i, dist[i]);
    }
}

// Dijkstra's single-source shortest path algorithm
void dijkstra(int graph[V][V], int src) {
    int dist[V];
    bool sptSet[V];
    
    // Initialize distances as INFINITE, sptSet as false
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        sptSet[i] = false;
    }
    
    dist[src] = 0;
    
    // Find shortest path for all vertices
    for (int count = 0; count < V; count++) {
        // Pick minimum distance vertex not yet processed
        int u = minDistance(dist, sptSet);
        sptSet[u] = true;
        
        // Update distances of adjacent vertices
        for (int v = 0; v < V; v++) {
            // Update if: not processed, edge exists, path through u is shorter
            if (!sptSet[v] && graph[u][v] && dist[u] != INT_MAX
                && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
    
    printSolution(dist);
}

int main() {
    int graph[V][V] = {
        {0, 4, 0, 0, 0, 0, 0, 8, 0},
        {4, 0, 8, 0, 0, 0, 0, 11, 0},
        {0, 8, 0, 7, 0, 4, 0, 0, 2},
        {0, 0, 7, 0, 9, 14, 0, 0, 0},
        {0, 0, 0, 9, 0, 10, 0, 0, 0},
        {0, 0, 4, 14, 10, 0, 2, 0, 0},
        {0, 0, 0, 0, 0, 2, 0, 1, 6},
        {8, 11, 0, 0, 0, 0, 1, 0, 7},
        {0, 0, 2, 0, 0, 0, 6, 7, 0}
    };
    
    int sourceVertex = 0;
    printf("Dijkstra's Algorithm (Source Vertex: %d)\n", sourceVertex);
    dijkstra(graph, sourceVertex);
    return 0;
}