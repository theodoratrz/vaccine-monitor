#ifndef BST_H
#define BST_H

typedef struct bst_tree* Tree;
typedef struct bst_node* TreeNode;
#include "compareFunctions.h"

// creates and initializes a binary search tree
Tree tree_create(compare_function compare);

// returns tree's size
int tree_size(Tree t);

// inserts the value in the tree
void tree_insert(Tree t, ptr value);

// finds the value of the node with key value
ptr tree_find(Tree t, ptr value);

// removes a value from the tree
void tree_remove(Tree t, ptr value);

// free all the memory of the tree
void destroy_tree(Tree t);

// prints all the elements of the tree recursively
void inorder(TreeNode root);

// returns the root of the tree
TreeNode tree_root(Tree t);

// counts the elements in the range [low_bound, upp_bound]
void tree_countElements(TreeNode node, ptr upp_bound, ptr low_bound, char* vname, compare_function compare,int*);

// counts the elements in the range [low_bound, upp_bound] and [age1,age2]
void tree_countElementsByAge(TreeNode node, char*, char*,int upp_bound, int low_bound, char* vname,compare_function compare, int* count);

#endif