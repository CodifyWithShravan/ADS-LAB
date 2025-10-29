#include <stdio.h>
#include <stdlib.h>
// Minimum degree 2: nodes have 1-3 keys, 2-4 children
#define t 2
typedef struct BTreeNode {
int keys[2*t-1];
struct BTreeNode* C[2*t];
int n;
int leaf;
} BTreeNode;
BTreeNode* root = NULL;
// Creates new node
BTreeNode* createNode(int leaf) {
BTreeNode* node = malloc(sizeof(BTreeNode));
node->leaf = leaf;
node->n = 0;
for (int i = 0; i < 2*t; i++) node->C[i] = NULL;
return node;
}
// Searches for key k
BTreeNode* search(BTreeNode* node, int k) {
int i = 0;
while (i < node->n && k > node->keys[i]) i++;
if (i < node->n && node->keys[i] == k) return node;
if (node->leaf) return NULL;
return search(node->C[i], k);
}
// In-order traversal
void traverse(BTreeNode* node) {
int i;
for (i = 0; i < node->n; i++) {
if (!node->leaf) traverse(node->C[i]);
printf(" %d", node->keys[i]);
}
if (!node->leaf) traverse(node->C[i]);
}
// Splits full child y of parent x at index i
void splitChild(BTreeNode* x, int i, BTreeNode* y) {
BTreeNode* z = createNode(y->leaf);
z->n = t - 1;
for (int j = 0; j < t-1; j++)
z->keys[j] = y->keys[j+t];
if (!y->leaf) {
for (int j = 0; j < t; j++)
z->C[j] = y->C[j+t];
}
y->n = t - 1;
for (int j = x->n; j >= i+1; j--)
x->C[j+1] = x->C[j];
x->C[i+1] = z;
for (int j = x->n-1; j >= i; j--)
x->keys[j+1] = x->keys[j];
x->keys[i] = y->keys[t-1];
x->n++;
}
// Inserts key k into non-full node x
void insertNonFull(BTreeNode* x, int k) {
int i = x->n - 1;
if (x->leaf) {
while (i >= 0 && x->keys[i] > k) {
x->keys[i+1] = x->keys[i];
i--;
}
x->keys[i+1] = k;
x->n++;
} else {
while (i >= 0 && x->keys[i] > k) i--;
i++;
if (x->C[i]->n == 2*t-1) {
splitChild(x, i, x->C[i]);
if (x->keys[i] < k) i++;
}
insertNonFull(x->C[i], k);
}
}
// Main insertion function
void insert(int k) {
if (!root) {
root = createNode(1);
root->keys[0] = k;
root->n = 1;
} else {
if (root->n == 2*t-1) {
BTreeNode* s = createNode(0);
s->C[0] = root;
splitChild(s, 0, root);
int i = (s->keys[0] < k) ? 1 : 0;
insertNonFull(s->C[i], k);
root = s;
} else {
insertNonFull(root, k);
}
}
}
int main() {
printf("B-Tree (t=2) Demonstration\n");
printf("Inserting: 10, 20, 5, 6, 12, 30, 7, 17\n");
insert(10);
insert(20);
insert(5);
insert(6);
insert(12);
insert(30);
insert(7);
insert(17);
printf("\n(iii) Display (In-order traversal): ");
traverse(root);
printf("\n\n");
int k = 6;
printf("(ii) Searching for %d... %s\n", k, search(root, k) ? "Found" : "Not Found");
k = 15;
printf("(ii) Searching for %d... %s\n", k, search(root, k) ? "Found" : "Not Found");
return 0;
}