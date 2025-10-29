#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TABLE_SIZE 17

// Represents a single key-value pair (no "next" pointer for linear probing)
typedef struct {
    char* key;
    int value;
    bool is_occupied;
} Pair;

// Hash table is an array of Pairs
typedef struct {
    Pair table[TABLE_SIZE];
} HashTable;

// Simple hash function: sum ASCII values mod TABLE_SIZE
unsigned int hash(const char* key) {
    unsigned long sum = 0;
    for (int i = 0; key[i]; i++) sum += key[i];
    return sum % TABLE_SIZE;
}

// Creates an empty hash table
HashTable* create_hash_table() {
    HashTable* ht = malloc(sizeof(HashTable));
    if (!ht) return NULL;
    for (int i = 0; i < TABLE_SIZE; i++) {
        ht->table[i].key = NULL;
        ht->table[i].value = 0;
        ht->table[i].is_occupied = false;
    }
    return ht;
}

// Inserts key-value pair using linear probing
void ht_insert(HashTable* ht, const char* key, int value) {
    unsigned int index = hash(key);
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        unsigned int probe_index = (index + i) % TABLE_SIZE;
        
        // Empty slot - insert here
        if (!ht->table[probe_index].is_occupied) {
            ht->table[probe_index].key = malloc(strlen(key) + 1);
            if (!ht->table[probe_index].key) return;
            strcpy(ht->table[probe_index].key, key);
            ht->table[probe_index].value = value;
            ht->table[probe_index].is_occupied = true;
            return;
        }
        
        // Key exists - update value
        if (!strcmp(ht->table[probe_index].key, key)) {
            ht->table[probe_index].value = value;
            return;
        }
        
        // Collision - continue probing
    }
    printf("Hash table is full!\n");
}

// Searches for a key using linear probing
bool ht_search(HashTable* ht, const char* key, int* value_out) {
    unsigned int index = hash(key);
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        unsigned int probe_index = (index + i) % TABLE_SIZE;
        
        // Found the key
        if (ht->table[probe_index].is_occupied && 
            !strcmp(ht->table[probe_index].key, key)) {
            *value_out = ht->table[probe_index].value;
            return true;
        }
        
        // Empty slot means key doesn't exist
        if (!ht->table[probe_index].is_occupied) return false;
        
        // Occupied by another key - keep probing
    }
    return false;
}

// Frees all memory
void free_hash_table(HashTable* ht) {
    if (!ht) return;
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (ht->table[i].is_occupied) free(ht->table[i].key);
    }
    free(ht);
}

int main() {
    HashTable* myTable = create_hash_table();
    if (!myTable) return 1;

    printf("Inserting pairs...\n");
    // "apple" and "grape" both hash to 1 - collision!
    ht_insert(myTable, "apple", 50);   // Slot 1
    ht_insert(myTable, "banana", 150); // Slot 15
    ht_insert(myTable, "grape", 200);  // Slot 1 full, probes to slot 2
    ht_insert(myTable, "kiwi", 90);    // Slot 10

    printf("\n--- Table State ---\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (myTable->table[i].is_occupied) {
            printf("Slot %2d: %s -> %d\n", i, 
                   myTable->table[i].key, myTable->table[i].value);
        }
    }

    printf("\n--- Searching ---\n");
    int price;
    if (ht_search(myTable, "grape", &price))
        printf("Price of 'grape': %d (Found after collision!)\n", price);
    else
        printf("'grape' not found.\n");

    if (ht_search(myTable, "mango", &price))
        printf("Price of 'mango': %d\n", price);
    else
        printf("'mango' not found.\n");

    free_hash_table(myTable);
    printf("\nHash table freed.\n");
    return 0;
}