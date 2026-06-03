#ifndef SKIP_LIST_H
#define SKIP_LIST_H

#include "compareFunctions.h"

#define MAX_LEVEL 32                                 
#define PROBABILITY 0.5                             // like flip coin
#define INT_MIN -1                                  // dummy's value

typedef struct skip_list* SkipList;
typedef struct skip_list_node* SkipNode;

// creates and initializes a skip list
SkipList skiplist_create();

// creates and initializes a skip node
SkipNode skipnode_create(ptr, int);

// inserts new key(int) with value(void*) to the skip list
void skiplist_insert(SkipList, int, ptr);

//deallocate the memory of the skip list
void skiplist_destroy(SkipList s);

// generates a random level for a node
int skiplist_randomLevel();

// removes the element with key(int)
void skiplist_remove(SkipList, int);

// find the node with key(int)
SkipNode skiplist_findNode(SkipList, int);

// returns the head of the skip list
SkipNode skiplist_getHead(SkipList);

// returns the current max level of the skip list
int skiplist_getCurrentLevel(SkipList);

// returns the next node 
SkipNode skiplist_getNextNode(SkipList, SkipNode);

// returns the node's value
ptr skiplist_getNodeValue(SkipList,SkipNode);

// prints the skip list
void skiplist_print(SkipList list);

// returns the first valid node of the list(not the dummy)
SkipNode skiplist_getFirstNode(SkipList list);

#endif