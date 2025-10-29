#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 5
#define MAX_EDGES 10

// Represents a graph edge
typedef struct {
    int src, dest, weight;
} Edge;

// Disjoint set for cycle detection
typedef struct {
    int parent[MAX_VERTICES];
} DisjointSet;

// Finds set of element i (with path compression)
int find(DisjointSet* ds, int i) {
    if (ds->parent[i] == i) return i;
    return ds->parent[i] = find(ds, ds->parent[i]);
}

// Unions two sets
void unionSet(DisjointSet* ds, int x, int y) {
    int rootX = find(ds, x);
    int rootY = find(ds, y);
    if (rootX != rootY) ds->parent[rootX] = rootY;
}

// Comparison function to sort edges by weight
int compareEdges(const void* a, const void* b) {
    return ((Edge*)a)->weight - ((Edge*)b)->weight;
}

// Kruskal's algorithm to find MST
void kruskalMST(Edge edges[], int numVertices, int numEdges) {
    // Sort edges by weight
    qsort(edges, numEdges, sizeof(Edge), compareEdges);
    
    // Initialize disjoint sets
    DisjointSet ds;
    for (int i = 0; i < numVertices; i++) ds.parent[i] = i;
    
    printf("Kruskal's Algorithm - Minimum Spanning Tree:\n");
    printf("Edge   Weight\n");
    
    int mstEdges = 0;
    for (int i = 0; i < numEdges && mstEdges < numVertices - 1; i++) {
        Edge e = edges[i];
        int rootSrc = find(&ds, e.src);
        int rootDest = find(&ds, e.dest);
        
        // If different sets, no cycle - add edge to MST
        if (rootSrc != rootDest) {
            printf("%d - %d    %d \n", e.src, e.dest, e.weight);
            unionSet(&ds, rootSrc, rootDest);
            mstEdges++;
        }
    }
}

int main() {
    int numVertices = 4;
    int numEdges = 5;
    
    // Graph as edge list
    Edge edges[MAX_EDGES] = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };
    /*
        (0)
       / | \
     10/ 6|  \5
      /  |   \
     (1) (2)--(3)
      \  /   4
       15
    */
    
    kruskalMST(edges, numVertices, numEdges);
    return 0;
}