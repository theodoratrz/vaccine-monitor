#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BST.h"
#include "compareFunctions.h"
#include "Citizen.h"

// struct of the binary search tree
struct bst_tree
{
	TreeNode root;
	int size;
	compare_function compare;						// compare function that keeps the order of the tree
};

// struct of the binary search nodes
struct bst_node
{
	TreeNode left;									// pointers to left and right children
	TreeNode right;
	ptr value;										// value of the node
};

// some help functions(not visible by the user)

// creates and initializes a tree node
TreeNode node_create(ptr value)
{
	TreeNode node = malloc(sizeof(*node));	
	node->left = NULL;
	node->right = NULL;
	node->value = value;
	return node;
}


// inserts the value based on the compare function
TreeNode node_insert(TreeNode node, ptr value, compare_function compare)
{
	// if tree is NULL, create it and return
	if(node == NULL)
		return node_create(value);

	if(compare(get_date(value), get_date(node->value)) < 0)			// compare the citizens based on the vaccination date
		node->left = node_insert(node->left, value, compare);		// if value < node->value we have to go left
	else if(compare(get_date(value), get_date(node->value)) > 0)
		node->right = node_insert(node->right, value, compare);		// if value > node->value we have to go right
	else
		node->value = value;										// else insert here

	return node;

}

// find the node with value
TreeNode node_find(TreeNode node, ptr value, compare_function compare)
{
	//if the tree doesn't exist return NULL
	if(node == NULL)
		return NULL;
	int c = compare(value, get_date(node->value));					// compare the citizens based on the vaccination date
	if(c < 0)
		return node_find(node->left, value, compare);				// if value < node->value we have to go left
	else if(c > 0)
		return node_find(node->right, value, compare);				// if value > node->value we have to go right
	else
		return node;												// else we found the node
}

// free memory
void node_destroy(TreeNode node)
{
	if(node == NULL)
		return;
	node_destroy(node->left);
	node_destroy(node->right);

	//delete_citizen(node->value);
	free(node);
}

// create and initialize the binary search tree 
Tree tree_create(compare_function compare)
{
	Tree tr = malloc(sizeof(*tr));
	tr->root = NULL;
	tr->size = 0;
	tr->compare = compare;

	return tr;
}

int tree_size(Tree t)
{
	return t->size;
}

// insert in the tree the value
void tree_insert(Tree t, ptr value)
{
	t->root = node_insert(t->root, value, t->compare);
	t->size++;
}

ptr tree_find(Tree t, ptr value)
{
	TreeNode node = node_find(t->root, get_date(value), t->compare);
	if(node != NULL)
		return node->value;
	return NULL;		
}

void destroy_tree(Tree t)
{
	node_destroy(t->root);
	free(t);
}

TreeNode tree_root(Tree t)
{
	return t->root;
}

// use recursive in order to count all the elements in the range [dat1,date2]
void tree_countElements(TreeNode node, ptr upp_bound, ptr low_bound, char* vname, compare_function compare, int* count)
{
	if(node == NULL)
		return;
	int c = compare(get_date(node->value), low_bound);
	int h = compare(get_date(node->value), upp_bound);

	if(c > 0)
		tree_countElements(node->left, upp_bound, low_bound,vname, compare, count);
	if(c >= 0 && h <= 0)	// if the value is between low_bound and upp_bound increase the counter
	{
		if(!(strcmp(get_virus(node->value),vname)))	// check for the right virus(we don't want any virus)
		{
			(*count)++;
		}
	}
	if(h < 0)
		tree_countElements(node->right, upp_bound, low_bound,vname, compare,count);
	
}

// use recursive in order to count all the elements in the range [date1,date2] and range[age1,age2]
void tree_countElementsByAge(TreeNode node, char* upp_date, char* low_date, int upp_bound, int low_bound, char* vname,compare_function compare, int* count)
{
	if(node == NULL)
		return;
	int c = compare(get_date(node->value), low_date);		// we want to stay between the range of the dates and the range of the ages
	int h = compare(get_date(node->value), upp_date);		// so we first compare the dates(the "keys" of the tree)
	int a = get_age(node->value) - low_bound;				// then we check if the citizen is in the age range
	int b = get_age(node->value) - upp_bound;
	if(c > 0)
		tree_countElementsByAge(node->left,upp_date, low_date, upp_bound, low_bound,vname,compare, count);
	if(c >= 0 && h <= 0)	// if the value is between low_bound and upp_bound increase the counter
	{
		if(!(strcmp(get_virus(node->value),vname)))
		{
			if(a >= 0 && b <= 0)
				(*count)++;
		}
	}
	if(h < 0)
		tree_countElementsByAge(node->right, upp_date, low_date, upp_bound, low_bound,vname,compare, count);
	
}