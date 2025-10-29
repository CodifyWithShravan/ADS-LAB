#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TABLE_SIZE 17

// Node represents a key-value pair in a linked list
typedef struct Node {
    char* key;
    int value;
    struct Node* next;
} Node;

// Dictionary is an array of linked lists
typedef struct {
    Node* table[TABLE_SIZE];
} Dictionary;

// Simple hash function: sum ASCII values mod TABLE_SIZE
unsigned int hash(const char* key) {
    unsigned long sum = 0;
    for (int i = 0; key[i]; i++) sum += key[i];
    return sum % TABLE_SIZE;
}

// Creates an empty dictionary
Dictionary* create_dictionary() {
    Dictionary* dict = malloc(sizeof(Dictionary));
    if (!dict) return NULL;
    for (int i = 0; i < TABLE_SIZE; i++) dict->table[i] = NULL;
    return dict;
}

// Inserts or updates a key-value pair
void dict_insert(Dictionary* dict, const char* key, int value) {
    unsigned int index = hash(key);
    
    // Update if key exists
    for (Node* curr = dict->table[index]; curr; curr = curr->next) {
        if (!strcmp(curr->key, key)) {
            curr->value = value;
            return;
        }
    }
    
    // Create new node
    Node* node = malloc(sizeof(Node));
    if (!node) return;
    node->key = malloc(strlen(key) + 1);
    if (!node->key) { free(node); return; }
    strcpy(node->key, key);
    node->value = value;
    node->next = dict->table[index];
    dict->table[index] = node;
}

// Searches for a key, returns true if found
bool dict_search(Dictionary* dict, const char* key, int* value_out) {
    for (Node* curr = dict->table[hash(key)]; curr; curr = curr->next) {
        if (!strcmp(curr->key, key)) {
            *value_out = curr->value;
            return true;
        }
    }
    return false;
}

// Deletes a key-value pair
void dict_delete(Dictionary* dict, const char* key) {
    unsigned int index = hash(key);
    Node *curr = dict->table[index], *prev = NULL;
    
    while (curr) {
        if (!strcmp(curr->key, key)) {
            if (prev) prev->next = curr->next;
            else dict->table[index] = curr->next;
            free(curr->key);
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

// Frees all memory
void free_dictionary(Dictionary* dict) {
    if (!dict) return;
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* curr = dict->table[i];
        while (curr) {
            Node* temp = curr;
            curr = curr->next;
            free(temp->key);
            free(temp);
        }
    }
    free(dict);
}

int main() {
    Dictionary* fruitPrices = create_dictionary();
    if (!fruitPrices) return 1;

    printf("Inserting items...\n");
    dict_insert(fruitPrices, "apple", 50);
    dict_insert(fruitPrices, "banana", 150);
    dict_insert(fruitPrices, "orange", 75);
    dict_insert(fruitPrices, "grape", 200);
    dict_insert(fruitPrices, "kiwi", 90);

    printf("\n--- Searching ---\n");
    int price;
    if (dict_search(fruitPrices, "banana", &price))
        printf("Price of 'banana': %d\n", price);
    else
        printf("Item 'banana' not found.\n");

    if (dict_search(fruitPrices, "mango", &price))
        printf("Price of 'mango': %d\n", price);
    else
        printf("Item 'mango' not found.\n");

    printf("\n--- Updating ---\n");
    dict_insert(fruitPrices, "apple", 60);
    if (dict_search(fruitPrices, "apple", &price))
        printf("NEW price of 'apple': %d\n", price);

    printf("\n--- Deleting ---\n");
    dict_delete(fruitPrices, "orange");
    if (dict_search(fruitPrices, "orange", &price))
        printf("Price of 'orange': %d\n", price);
    else
        printf("Item 'orange' not found.\n");

    free_dictionary(fruitPrices);
    printf("\nDictionary freed.\n");
    return 0;
}