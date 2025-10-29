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
// Node with one child or no child
if (!root->left) {
Node* temp = root->right;
free(root);
return temp;
} else if (!root->right) {
Node* temp = root->left;
free(root);
return temp;
}
// Node with two children - get inorder successor
Node* temp = minValueNode(root->right);
root->key = temp->key;
root->right = deleteNode(root->right, temp->key);
}
return root;
}
// InOrder traversal (prints sorted)
void inOrder(Node* root) {
if (root) {
inOrder(root->left);
printf("%d ", root->key);
inOrder(root->right);
}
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
printf("InOrder traversal (sorted): ");
inOrder(root);
printf("\n\n");
int keyToSearch = 40;
printf("Searching for %d... %s\n", keyToSearch, search(root, keyToSearch) ? "Found" : "Not Found");
keyToSearch = 90;
printf("Searching for %d... %s\n\n", keyToSearch, search(root, keyToSearch) ? "Found" : "Not Found");
printf("Deleting 20 (leaf node)...\n");
root = deleteNode(root, 20);
printf("InOrder after deleting 20: ");
inOrder(root);
printf("\n\n");
printf("Deleting 30 (node with one child)...\n");
root = deleteNode(root, 30);
printf("InOrder after deleting 30: ");
inOrder(root);
printf("\n\n");
printf("Deleting 50 (root node with two children)...\n");
root = deleteNode(root, 50);
printf("InOrder after deleting 50: ");
inOrder(root);
printf("\n");
return 0;
}