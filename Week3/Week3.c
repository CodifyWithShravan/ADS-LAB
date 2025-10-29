#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
int key;
struct Node *left, *right;
} Node;
Node* newNode(int item) {
Node* temp = malloc(sizeof(Node));
temp->key = item;
temp->left = temp->right = NULL;
return temp;
}
// Searches for key in BST
Node* search(Node* root, int key) {
if (!root || root->key == key) return root;
return (root->key < key) ? search(root->right, key) : search(root->left, key);
}
// Inserts key into BST
Node* insert(Node* node, int key) {
if (!node) return newNode(key);
if (key < node->key)
node->left = insert(node->left, key);
else if (key > node->key)
node->right = insert(node->right, key);
return node;
}
// Finds minimum value node (leftmost)
Node* minValueNode(Node* node) {
Node* current = node;
while (current && current->left) current = current->left;
return current;
}
// Deletes key from BST
Node* deleteNode(Node* root, int key) {
if (!root) return root;
if (key < root->key)
root->left = deleteNode(root->left, key);
else if (key > root->key)
root->right = deleteNode(root->right, key);
else {
if (!root->left) {
Node* temp = root->right;
free(root);
return temp;
} else if (!root->right) {
Node* temp = root->left;
free(root);
return temp;
}
Node* temp = minValueNode(root->right);
root->key = temp->key;
root->right = deleteNode(root->right, temp->key);
}
return root;
}
// InOrder (Left, Root, Right) - prints sorted
void inOrder(Node* root) {
if (root) {
inOrder(root->left);
printf("%d ", root->key);
inOrder(root->right);
}
}
// PreOrder (Root, Left, Right)
void preOrder(Node* root) {
if (root) {
printf("%d ", root->key);
preOrder(root->left);
preOrder(root->right);
}
}
// PostOrder (Left, Right, Root)
void postOrder(Node* root) {
if (root) {
postOrder(root->left);
postOrder(root->right);
printf("%d ", root->key);
}
}
// Calculates tree height
int height(Node* node) {
if (!node) return 0;
int lh = height(node->left);
int rh = height(node->right);
return (lh > rh ? lh : rh) + 1;
}
// Prints nodes at given level (ltr: 1=L->R, 0=R->L)
void printGivenLevel(Node* root, int level, int ltr) {
if (!root) return;
if (level == 1)
printf("%d ", root->key);
else if (level > 1) {
if (ltr) {
printGivenLevel(root->left, level - 1, ltr);
printGivenLevel(root->right, level - 1, ltr);
} else {
printGivenLevel(root->right, level - 1, ltr);
printGivenLevel(root->left, level - 1, ltr);
}
}
}
// Zigzag level order traversal
void printLevelOrderZigZag(Node* root) {
int h = height(root);
int ltr = 1;
for (int i = 1; i <= h; i++) {
printGivenLevel(root, i, ltr);
ltr = !ltr;
}
}
// Finds Lowest Common Ancestor in BST
Node* findLCA(Node* root, int n1, int n2) {
if (!root) return NULL;
if (n1 < root->key && n2 < root->key)
return findLCA(root->left, n1, n2);
if (n1 > root->key && n2 > root->key)
return findLCA(root->right, n1, n2);
return root;
}
int main() {
Node* root = NULL;
printf("Inserting: 50, 30, 70, 20, 40, 60, 80\n");
root = insert(root, 50);
insert(root, 30);
insert(root, 70);
insert(root, 20);
insert(root, 40);
insert(root, 60);
insert(root, 80);
printf("\n (i) InOrder traversal (sorted): ");
inOrder(root);
printf("\n(ii) PreOrder traversal: ");
preOrder(root);
printf("\n(iii) PostOrder traversal: ");
postOrder(root);
printf("\n\n (3b) Zigzag Level Order Traversal: ");
printLevelOrderZigZag(root);
printf("\n\n (3c) Finding LCAs:\n");
int n1 = 20, n2 = 40;
Node* lca = findLCA(root, n1, n2);
printf("LCA of %d and %d is: %d\n", n1, n2, lca->key);
n1 = 60; n2 = 20;
lca = findLCA(root, n1, n2);
printf("LCA of %d and %d is: %d\n\n", n1, n2, lca->key);
int keyToSearch = 40;
printf("Searching for %d... %s\n", keyToSearch, search(root, keyToSearch) ? "Found" : "Not Found");
keyToSearch = 90;
printf("Searching for %d... %s\n\n", keyToSearch, search(root, keyToSearch) ? "Found" : "Not Found");
printf("Deleting 20 (leaf node)...\n");
root = deleteNode(root, 20);
printf("InOrder after deleting 20: ");
inOrder(root);
printf("\n\nDeleting 30 (node with one child)...\n");
root = deleteNode(root, 30);
printf("InOrder after deleting 30: ");
inOrder(root);
printf("\n\nDeleting 50 (root node with two children)...\n");
root = deleteNode(root, 50);
printf("InOrder after deleting 50: ");
inOrder(root);
printf("\n");
return 0;
}