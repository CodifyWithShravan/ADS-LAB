#include <stdio.h>
#include <stdbool.h>

#define V 5

// Recursive DFS helper
void dfs_recursive(int graph[V][V], int v, bool visited[]) {
    // Mark current vertex as visited and print
    visited[v] = true;
    printf("%d ", v);
    
    // Recurse for all unvisited adjacent vertices
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && !visited[i]) {
            dfs_recursive(graph, i, visited);
        }
    }
}

// Depth-First Search traversal
void dfs(int graph[V][V], int startVertex) {
    bool visited[V] = {false};
    printf("DFS Traversal: ");
    dfs_recursive(graph, startVertex, visited);
    printf("\n");
}

int main() {
    /*
        (0)-----(1)
         | \     |
         |  \    |
        (4)  (2)-(3)
    */
    int graph[V][V] = {
        {0, 1, 1, 0, 1},
        {1, 0, 0, 1, 0},
        {1, 0, 0, 1, 0},
        {0, 1, 1, 0, 0},
        {1, 0, 0, 0, 0}
    };
    
    dfs(graph, 0);
    return 0;
}