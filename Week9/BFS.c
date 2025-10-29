#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 5

// Simple Queue for BFS
typedef struct {
    int items[MAX_VERTICES];
    int front, rear;
} Queue;

Queue* createQueue() {
    Queue* q = malloc(sizeof(Queue));
    q->front = q->rear = -1;
    return q;
}

bool isEmpty(Queue* q) {
    return q->rear == -1;
}

void enqueue(Queue* q, int value) {
    if (q->rear == MAX_VERTICES - 1) {
        printf("Queue is full!\n");
    } else {
        if (q->front == -1) q->front = 0;
        q->items[++q->rear] = value;
    }
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->items[q->front++];
    if (q->front > q->rear) q->front = q->rear = -1;
    return item;
}

// Breadth-First Search traversal
void bfs(int graph[MAX_VERTICES][MAX_VERTICES], int startVertex, int numVertices) {
    bool visited[MAX_VERTICES] = {false};
    Queue* q = createQueue();
    
    // Mark start vertex as visited and enqueue
    visited[startVertex] = true;
    enqueue(q, startVertex);
    
    printf("BFS Traversal: ");
    while (!isEmpty(q)) {
        // Dequeue and print vertex
        int current = dequeue(q);
        printf("%d ", current);
        
        // Visit all unvisited adjacent vertices
        for (int v = 0; v < numVertices; v++) {
            if (graph[current][v] && !visited[v]) {
                visited[v] = true;
                enqueue(q, v);
            }
        }
    }
    printf("\n");
    free(q);
}

int main() {
    int numVertices = 5;
    /*
        (0)-----(1)
         | \     |
         |  \    |
        (4)  (2)-(3)
    */
    int graph[MAX_VERTICES][MAX_VERTICES] = {
        {0, 1, 1, 0, 1},
        {1, 0, 0, 1, 0},
        {1, 0, 0, 1, 0},
        {0, 1, 1, 0, 0},
        {1, 0, 0, 0, 0}
    };
    
    bfs(graph, 0, numVertices);
    return 0;
}