#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "List.h"
#include "Hashfunc.h"
#include "Hashtable.h"

// we know that it's efficient if we use prime numbers for hash table's size
int prime_sizes[] = {53, 97, 193, 389, 769, 1543, 3079, 6151, 12289, 24593, 49157, 98317, 196613, 393241,
	786433, 1572869, 3145739, 6291469, 12582917, 25165843, 50331653, 100663319, 201326611, 402653189, 805306457, 1610612741};

//hash table's struct
struct hash_table
{
    int size;           // the capacity of the hash table(immutable in this program)
    int nofElements;    // the number of elements that are in the hash table(current size)
    List* array;        // an array of lists
    compare_function compare;
};

// a hash table node includes a key and a value
struct hash_table_node
{
  ptr key;
  ptr value;  
};

HashTable table_create(compare_function compare)
{
    HashTable h = malloc(sizeof(*h));       // memory allocation for the hash table
    if(h == NULL)                           // check if the memory was successfully allocated
    {
        printf("Memory not allocated\n");
        exit(1);
    }

    h->size = prime_sizes[0];                                // set hash table's size equal to the argument
    h->nofElements = 0;                         // but the table is currently empty
    h->compare = compare;
    h->array = malloc(h->size * sizeof(List));  
    for(int i = 0; i < h->size; i++)            // initialize all the lists of the table
    {
        h->array[i] = list_create();
    }
    return h;
}

int get_table_size(HashTable h)
{
    return h->size;
}

int get_table_elements(HashTable h)             // returns the current number of elements
{
    return h->nofElements;
}

void table_rehash(HashTable table) {
	// keep old size
	int old_size = table->size;
	List* old_array = table->array;

	// find new size of the table
    //we take the next element of the prime sizes table 
	int p = sizeof(prime_sizes) / sizeof(int);	
	for (int i = 0; i < p; i++) 
    {				
		if (prime_sizes[i] > old_size) 
        {
			table->size= prime_sizes[i]; 
			break;
		}
	}							

	// Create a bigger hash table
	table->array = malloc(table->size * sizeof(List));
    for(int i = 0; i < table->size; i++)            // initialize all the lists of the table
    {
        table->array[i] = list_create();
    }
	// We place only the entries that have a filled list
	table->nofElements = 0;
	HashNode temp;
	for (int i = 0; i < old_size; i++)
	{
		if( (old_array[i] == NULL) || (get_list_size(old_array[i]) == 0) )	// check for empty list or no list at all
		{
			continue;
		}
		else
		{
			for(LNode node = list_first_node(old_array[i]); node != NULL; node = list_node_next(old_array[i], node))
			{
				temp = list_get_value(old_array[i], node);
				table_insert(table, temp->key, temp->value);
			}
		}
	}

    // deallocate all the lists of the old array
    for(int i =0; i < old_size; i++)
    {
        list_delete(old_array[i]);
    }
        
	//deallocate the array
	free(old_array);
}

// insert the pair (student_id, student) in the hash table
// if the id exists, replace the value with the new one(no duplicate keys allowed)
void table_insert(HashTable h, char* key, ptr value)
{
    HashNode node = malloc(sizeof(*node));      // allocate memory for the new node
    if(node == NULL)                            // check if the memory was successfully allocated
    {
        printf("Memory not allocated\n");
    }

    node->key = key;                      // initialize the hash node with the key(id)
    node->value = value;  

    HashNode temp = table_find_node(h, key);  // check if the key already exists in the table
    int pos = djb2(key) % h->size;                  // find the position of the key
    
   if(temp != NULL)                                // if the key exists
    {
        if(temp->value != value)                        // and the new value is different from the current
        {
            temp->value = value;                        // and replce it with the new
        }
        
    }
    else                                            // if the key doesn't exist
    {
        list_insert(h->array[pos], NULL, node);     // insert the node in the hash table
        h->nofElements++;                           // increase the number of elements
    }
    float load_factor = (float)h->nofElements / (float)h->size;
	if (load_factor > MAX_LOAD_FACTOR)
		table_rehash(h);
}

void table_remove(HashTable h, char* key, ptr value)
{
    HashNode node = table_find_node(h, key);         // check if the key already exists in the table
    if(node != NULL)                                // if it does,
    {
        int pos = djb2(key) % h->size;                     // find its position

        if(get_list_size(h->array[pos]) == 1)       // if the list has only 1 element
        {
            list_remove(h->array[pos], NULL);       // instantly remove it
        }
        else                                        // if not,
        {
            LNode prev = NULL;                      // keep node's previous node
            LNode itr;                              // because we want to remove prev's next

            for(itr = list_first_node(h->array[pos]); itr != NULL; itr = list_node_next(h->array[pos], itr))
            {
                HashNode temp = list_get_value(h->array[pos], itr);
                if(h->compare(temp->key,key))                 // when we find the key, exit the loop
                {
                    break;
                }
                prev = itr;
            }
            if(itr != NULL)
            {
                list_remove(h->array[pos], prev);   // remove itr
            }
        }
        
        h->nofElements--;                           // decrease the number of elements
    }
}

HashNode table_first_node(HashTable h)
{
    for(int i = 0; i < h->size; i++)                // we start from the 1st cell of the array
    {                               
        if(h->array[i] != NULL)                     // until we find the first filled list
        {
            if(get_list_size(h->array[i]) != 0 )
            {
                return (HashNode)list_get_value(h->array[i], list_first_node(h->array[i]));
            }
        }
    }

    return NULL;    // if table is empty return NULL
}

// compare two hash nodes based on their keys
int compare_hashnodes(ptr p1, ptr p2)
{
    HashNode n1 = (HashNode)p1;
    HashNode n2 = (HashNode)p2;

    return compare_strings(n1->key, n2->key);
}
HashNode table_next_node(HashTable h, HashNode node)
{
    int pos = djb2(node->key) % h->size;    // find key's position
	// If there is no other element in the current list(node is the last node) 
	// we search for the next filled list and return its first element
    LNode n = list_node_next(h->array[pos], list_find(h->array[pos], node, h->compare));
	if( n == NULL)
	{
		pos++;
		while(pos < h->size-1)
		{
			if(h->array[pos] == NULL)
			{
				pos+=1;
			}
			else
			{
				if(get_list_size(h->array[pos]) == 0)
				{
					pos+=1;
				}
				else
				{
					break;
				}
				
			}
			
		}

		if (pos < h->size-1)
		{
			return (HashNode)list_get_value(h->array[pos], list_first_node(h->array[pos]) );
		}
		else
		{
			return NULL;
		}
	}
    return (HashNode)list_get_value(h->array[pos],n);

  

}

// returns node's key
ptr table_get_key(HashTable h, HashNode node)
{
    return node->key;
}

// returns node's value(the student)
ptr table_get_value(HashTable h, HashNode node)
{
    return node->value;
}

HashNode table_find_node(HashTable h, char* key)
{
    // find key's position
    int pos = djb2(key) % h->size;
    if(h->array[pos] != NULL)   
    {
        if(get_list_size(h->array[pos]) > 0)
        {
            // iterate the list 
            for(LNode node = list_first_node(h->array[pos]); node != NULL; node = list_node_next(h->array[pos], node))
            {
                HashNode temp = list_get_value(h->array[pos],node );
                if( (temp != NULL) )
                {
                    if(h->compare(temp->key,key) == 0)      // find the element and return it
                    {
                        return temp;
                    }
                }
                
            }
        }
    }
    

    return NULL;    // if it doesn't exist return NULL
}

ptr table_find_value(HashTable table, char* key)  
{
    HashNode node = table_find_node(table, key);    // check if the key already exists in the table
    if(node != NULL)
    {
        return node->value;                         // if it does return its value
    }

    return NULL;                                    // else return NULL
}

// free the memory
void table_delete(HashTable h)
{
    for(int i = 0; i < h->size; i++)                // for every list
    {
        if(h->array[i] != NULL)
        {
            list_delete(h->array[i]);               // delete it
        }
    }

    free(h->array);                                 // free the array
    free(h);                                        // free the hash table
}

int table_PopulationSum(HashTable table, char* value)
{
    int counter = 0;
    Citizen c;
    for(HashNode node = table_first_node(table); node != NULL; node = table_next_node(table, node))
    {
        c = table_get_value(table, node);
        if(!strcmp(get_virus(c), value))
            counter++;
    }
    return counter;
}

