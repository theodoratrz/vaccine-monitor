#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "initialize_functions.h"
#include "BST.h"

void init_function(FILE* source, HashTable table, List viruslist, HashTable countriesTable, int bsize)
{
    char c;
    int i = 0, n7=0, index=0,vflag=0;
    char *w1, *w2, *w3, *w4, *w5, *w6, *w7, *w8;
    Virus vir;

    while(1)
    {  
        c = getc(source);       // read citizens from the file
        if(feof(source))        // stop when eof
        {
            break;
        }
        
        if (c == ' ') {          // igonre spaces
            if (i > 8)          // max number of arguments are 8(citizen's arguments)
            {
                printf("Invalid input\n");
                exit(1);
            }
            else
            {
                i++;
                index = 0;
                continue;
            }                      
        }
        else if (c == '\n')                 // when read new line character
        {
            if ( i<7 )
            {
                printf("Input Error.\n");   // if argument is missing
                exit(1);
            }
            else
            {
                int n5 = atoi(w5);          // convert age and state to integers
                if(!strcmp(w7, "NO"))
                    n7=0;
                else
                    n7=1;
                
                if(n7 == 1 && i == 8)
                {
                    printf("Error in Record: %s %s %s %s %d %s\n", w1, w2, w3, w4, n5, w6);
                    i = 0;
                    vflag = 0;
                    index = 0;
                    free(w1);
                    free(w2);
                    free(w3);
                    free(w4);
                    free(w5);
                    free(w6);
                    free(w7);
                    free(w8);
                   
                    continue;
                }
                else if(n7 ==0 && i == 9)
                {
                    printf("Error in Record: %s %s %s %s %d %s\n", w1, w2, w3, w4, n5, w6);
                    i = 0;
                    vflag = 0;
                    index = 0;
                    free(w1);
                    free(w2);
                    free(w3);
                    free(w4);
                    free(w5);
                    free(w6);
                    free(w7);
                    free(w8);
                   
                    continue;
                }
                Citizen cit = create_citizen(w1, w2, w3, w4, n5, w6);
                set_citizen_state(cit, n7);
                if(get_state(cit))
                    set_citizen_date(cit, w8);
                

                // check if citizen's virus already exists in the viruses' list
                vir = create_virusData(get_virus(cit), bsize);
                if(list_find(viruslist, vir, compare_virus) == NULL)
                {
                    list_insert(viruslist, NULL, vir);
                    vflag = 1;  // set flag to 1. if vflag = 1 it means the struct is used and we must not destroy it(it will be destroyed later)
                                // if the flag is 0 , we can destroy it , so we don't have memory leaks
                }

                // check if the citizen exists in citizens' table
                // if not, insert it in the table, and in the right skip list/bloomfilter
                Citizen temp = table_find_value(table, get_id(cit));
                if(temp != NULL)
                {   
                    int m = compare_citizen(temp, cit);
                    if(m == -1)
                    {
                        printf("Error in Record: ");
                        print_citizen(cit); 
                    }                
                }
                else   
                {
                    table_insert(table, get_id(cit), cit);   
                    virus_insert_citizen(list_get_value(viruslist, list_find(viruslist, vir, compare_virus)), cit);
                }

                // if state is YES , we need to insert the record to countries table
                if(get_state(cit))
                {
                    HashNode h = table_find_node(countriesTable, get_country(cit));
                    // if country doesn't exist in countries' table, insert it
                    if(h == NULL)
                    {
                        // create country's tree
                        Tree t = tree_create(compare_date);
                        tree_insert(t, cit);
                        table_insert(countriesTable, get_country(cit), t);
                    }
                    else
                    {
                        // check if the citizen exists in country's tree
                        // if not, insert it to the tree
                        Tree t = table_get_value(countriesTable, h);
                        if(tree_find(t, cit) == NULL)
                            tree_insert(t, cit);
                    
                    }
                    
                }

                // everytime a record is read and inserted, free memory
                free(w1);
                free(w2);
                free(w3);
                free(w4);
                free(w5);
                free(w6);
                free(w7);
                free(w8);
                if (!vflag)
                {
                    virus_delete(vir);   /* virus_delete also calls free(vir) */
                } 
                i = 0;
                vflag = 0;
                index = 0;
                continue;
            }            
        }     
        switch (i)                              // switch case depending in i
        {
            case 0:                             // allocate memory for the words
                w1 = malloc(sizeof(char)*5);
                w2 = malloc(sizeof(char)*13);
                w3 = malloc(sizeof(char)*13);
                w4 = malloc(sizeof(char)*35);
                w5 = malloc(sizeof(char)*4);
                w6 = malloc(sizeof(char)*25);
                w7 = malloc(sizeof(char)*4);
                w8 = malloc(sizeof(char)*11);
                i = 1;
            case 1:
               // append the strings with the new character
                w1[index] = c;
                w1[index+1] = '\0';
                index++;
                break;
            case 2:
               // append the strings with the new character
                w2[index] = c;
                w2[index+1] = '\0';
                index++;
                break;
            case 3:
               // append the strings with the new character
                w3[index] = c;
                w3[index+1] = '\0';
                index++;
                break;
            case 4:
               // append the strings with the new character
                w4[index] = c;
                w4[index+1] = '\0';
                index++;
                break;
            case 5:
               // append the strings with the new character
                w5[index] = c;
                w5[index+1] = '\0';
                index++;
                break;
            case 6:
               // append the strings with the new character
                w6[index] = c;
                w6[index+1] = '\0';
                index++;
                break;  
            case 7:
               // append the strings with the new character
                w7[index] = c;
                w7[index+1] = '\0';
                index++;
                break; 
            case 8:
                // if state is yes, read the date
                if(!strcmp(w7, "YES"))
                {
                    w8[index] = c;
                    w8[index+1] = '\0';
                    index++;
                }
                else
                    w8 = NULL;
                break;      
        }
    }
   
}

