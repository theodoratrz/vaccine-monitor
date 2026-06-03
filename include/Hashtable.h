#ifndef HASHTABLE_H
#define HASHTABLE_h

#include "compareFunctions.h"

#define MAX_LOAD_FACTOR 0.9

typedef struct hash_table* HashTable; 
typedef struct hash_table_node* HashNode;

// creates and returns a hash table
HashTable table_create(compare_function);

// returns the capacity of the hash table
int get_table_size(HashTable);

void table_rehash(HashTable);

// returns number of elements that are in the hash table
int get_table_elements(HashTable);

// inserts a student in the hash table
void table_insert(HashTable, char*, ptr);

// removes a student from the hash table
void table_remove(HashTable, char*, ptr);

// finds and returns the node based on its key(int)
HashNode table_find_node(HashTable, char*);

// returns the value that is connected with the key(int)
ptr table_find_value(HashTable, char*);

// returns the first node of the hash table
HashNode table_first_node(HashTable);

// returns the node's next node
HashNode table_next_node(HashTable, HashNode);

// returns the node's key
ptr table_get_key(HashTable, HashNode);

// returns the node's value
ptr table_get_value(HashTable, HashNode);

// free the memory
void table_delete(HashTable);

int table_PopulationSum(HashTable table, char* value);

#endif 