#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define MAX_HEAP_SIZE 100
typedef struct {
int* arr;
int size;
int capacity;
} Heap;
Heap* createHeap(int capacity) {
Heap* h = malloc(sizeof(Heap));
h->arr = malloc(capacity * sizeof(int));
h->size = 0;
h->capacity = capacity;
return h;
}
void swap(int* a, int* b) {
int temp = *a;
*a = *b;
*b = temp;
}
int parent(int i) { return (i - 1) / 2; }
int leftChild(int i) { return 2 * i + 1; }
int rightChild(int i) { return 2 * i + 2; }
// Min Heap - fixes violation at index i (moves down)
void minHeapify(Heap* h, int i) {
int l = leftChild(i), r = rightChild(i), smallest = i;
if (l < h->size && h->arr[l] < h->arr[smallest]) smallest = l;
if (r < h->size && h->arr[r] < h->arr[smallest]) smallest = r;
if (smallest != i) {
swap(&h->arr[i], &h->arr[smallest]);
minHeapify(h, smallest);
}
}
// Inserts key into Min Heap
void insertMinHeap(Heap* h, int key) {
if (h->size == h->capacity) {
printf("Heap overflow\n");
return;
}
int i = h->size++;
h->arr[i] = key;
// Bubble up
while (i && h->arr[parent(i)] > h->arr[i]) {
swap(&h->arr[i], &h->arr[parent(i)]);
i = parent(i);
}
}
// Extracts minimum element
int extractMin(Heap* h) {
if (h->size <= 0) return INT_MAX;
if (h->size == 1) return h->arr[--h->size];
int root = h->arr[0];
h->arr[0] = h->arr[--h->size];
minHeapify(h, 0);
return root;
}
// Max Heap - fixes violation at index i (moves down)
void maxHeapify(Heap* h, int i) {
int l = leftChild(i), r = rightChild(i), largest = i;
if (l < h->size && h->arr[l] > h->arr[largest]) largest = l;
if (r < h->size && h->arr[r] > h->arr[largest]) largest = r;
if (largest != i) {
swap(&h->arr[i], &h->arr[largest]);
maxHeapify(h, largest);
}
}
// Inserts key into Max Heap
void insertMaxHeap(Heap* h, int key) {
if (h->size == h->capacity) {
printf("Heap overflow\n");
return;
}
int i = h->size++;
h->arr[i] = key;
// Bubble up
while (i && h->arr[parent(i)] < h->arr[i]) {
swap(&h->arr[i], &h->arr[parent(i)]);
i = parent(i);
}
}
// Extracts maximum element
int extractMax(Heap* h) {
if (h->size <= 0) return INT_MIN;
if (h->size == 1) return h->arr[--h->size];
int root = h->arr[0];
h->arr[0] = h->arr[--h->size];
maxHeapify(h, 0);
return root;
}
void printHeap(Heap* h) {
for (int i = 0; i < h->size; i++) printf("%d ", h->arr[i]);
printf("\n");
}
// Finds Kth smallest using Max Heap of size k
int findKthSmallest(int array[], int n, int k) {
Heap* maxH = createHeap(k);
for (int i = 0; i < k; i++) insertMaxHeap(maxH, array[i]);
for (int i = k; i < n; i++) {
if (array[i] < maxH->arr[0]) {
maxH->arr[0] = array[i];
maxHeapify(maxH, 0);
}
}
int kthSmallest = maxH->arr[0];
free(maxH->arr);
free(maxH);
return kthSmallest;
}
// Finds Kth largest using Min Heap of size k
int findKthLargest(int array[], int n, int k) {
Heap* minH = createHeap(k);
for (int i = 0; i < k; i++) insertMinHeap(minH, array[i]);
for (int i = k; i < n; i++) {
if (array[i] > minH->arr[0]) {
minH->arr[0] = array[i];
minHeapify(minH, 0);
}
}
int kthLargest = minH->arr[0];
free(minH->arr);
free(minH);
return kthLargest;
}
int main() {
printf("--- Min Heap ---\n");
Heap* minH = createHeap(MAX_HEAP_SIZE);
insertMinHeap(minH, 30);
insertMinHeap(minH, 20);
insertMinHeap(minH, 15);
insertMinHeap(minH, 5);
insertMinHeap(minH, 10);
printf("Min Heap array: ");
printHeap(minH);
printf("Extracted min: %d\n", extractMin(minH));
printf("Min Heap after extraction: ");
printHeap(minH);
printf("\n--- Max Heap ---\n");
Heap* maxH = createHeap(MAX_HEAP_SIZE);
insertMaxHeap(maxH, 10);
insertMaxHeap(maxH, 20);
insertMaxHeap(maxH, 15);
insertMaxHeap(maxH, 30);
insertMaxHeap(maxH, 40);
printf("Max Heap array: ");
printHeap(maxH);
printf("Extracted max: %d\n", extractMax(maxH));
printf("Max Heap after extraction: ");
printHeap(maxH);
printf("\n--- Kth Element Demo ---\n");
int arr[] = {12, 3, 5, 7, 19, 26, 2};
int n = sizeof(arr) / sizeof(arr[0]);
int k = 3;
printf("Array: ");
for(int i = 0; i < n; i++) printf("%d ", arr[i]);
printf("\nK = %d\n", k);
printf("Kth smallest element is: %d\n", findKthSmallest(arr, n, k));
printf("Kth largest element is: %d\n", findKthLargest(arr, n, k));
free(minH->arr);
free(minH);
free(maxH->arr);
free(maxH);
return 0;
}