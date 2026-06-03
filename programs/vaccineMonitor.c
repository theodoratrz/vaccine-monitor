#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "Bloom_filter.h"
#include "Skippedlist.h"
#include "initialize_functions.h"
#include "reading_stdin.h"
#include "compareFunctions.h"
#include "VirusData.h"
#include "BST.h"

int main(int argc, char* argv[])
{
    int bloomsize = 0;
    char*cmd;
    int *flag = malloc(sizeof(int));
    *flag = 0;
    FILE* fp;
    HashTable citizenTable = table_create(compare_strings);
    List virusList = list_create();
    HashTable countriesTable = table_create(compare_strings);

    /* Build today's date in DD-MM-YYYY format for vaccinateNow */
    char today_date[11];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    strftime(today_date, sizeof(today_date), "%d-%m-%Y", &tm);


    if(!strcmp(argv[1], "-b"))
    {
        bloomsize = atoi(argv[2]);
        fp = fopen(argv[4], "r");
        if(fp == NULL)
        {
            perror("Opening file\n");
            return 1;
        }
    }
    else
    {
        bloomsize = atoi(argv[4]);
        fp = fopen(argv[2], "r");
        if(fp == NULL)
        {
            perror("Opening file\n");
            return 1;
        }
    }

    // initialize all the data structures
    init_function(fp, citizenTable, virusList, countriesTable, bloomsize);
 
    //prompt
    while(1)
    {
        int age;
        char* vname, *fname,*lname,*country,*state,*date,*id,*temp;
        cmd = read_from_stdin(flag);
        if(!strcmp(cmd, "vaccineStatusBloom"))
        {
            // read from stdin
            id = read_from_stdin(flag);
            vname = read_from_stdin(flag);
            Citizen d = table_find_value(citizenTable, id);
            citizenIsVaccinatedBloom(virusList, d);
        }
        else if (!strcmp(cmd, "vaccineStatus"))
        {
            // read from stdin
            id = read_from_stdin(flag);
            Citizen d = table_find_value(citizenTable, id);
            if(d == NULL)
            {   
                printf("Citizen with id: %s doesn't exist\n", id);
                continue;
            }
            if(*flag == 0)
            {
                // case where "virus" is given in stdin
                vname = read_from_stdin(flag);
                citizenIsVaccinated(virusList, d, vname);
            }
            else
            {
                // case where "virus" isn't given in stdin
                citizenVaccinatedForEveryVirus(virusList, d);
            }
        }
        else if (!strcmp(cmd, "populationStatus"))
        {
            // read from stdin
           country = read_from_stdin(flag);
           vname = read_from_stdin(flag);
           date = read_from_stdin(flag);
           if(*flag == 0)
           {
               // case where "country" is given in stdin
               temp = read_from_stdin(flag);

               // print data for the country
               print_data_for_country(vname, country,date,temp, countriesTable, virusList);
           }
           else
           {
               // case where "country" isn't given in stdin
                // print data for every country in the countries table
                for(HashNode n = table_first_node(countriesTable); n != NULL; n = table_next_node(countriesTable,n))
                {
                    print_data_for_country(country,table_get_key(countriesTable,n) ,vname,date, countriesTable,virusList);
                }
           }
        }
        else if (!strcmp(cmd, "popStatusByAge"))
        {
            // read from stdin
            country = read_from_stdin(flag);
            vname = read_from_stdin(flag);
            date = read_from_stdin(flag);
            if(*flag == 0)
            {
                // case where "country" is given in stdin
                temp = read_from_stdin(flag);

                // print data for the country
                print_data_for_country_based_on_age(vname, country,date,temp,20, 0, countriesTable,virusList);
                print_data_for_country_based_on_age(vname, country,date,temp,40, 20, countriesTable,virusList);
                print_data_for_country_based_on_age(vname, country,date,temp,60, 40, countriesTable,virusList);
                print_data_for_country_based_on_age(vname, country,date,temp,120, 60, countriesTable,virusList);
            }
            else
            {
                // case where "country" isn't given in stdin
                // print data for every country in the countries table
                for(HashNode n = table_first_node(countriesTable); n != NULL; n = table_next_node(countriesTable,n))
                {
                    char* p = (char*)table_get_key(countriesTable,n);
                    print_data_for_country_based_on_age(country, p,vname,date,20, 0, countriesTable,virusList);
                    print_data_for_country_based_on_age(country, p,vname,date,40, 20, countriesTable,virusList);
                    print_data_for_country_based_on_age(country, p,vname,date,60, 40, countriesTable,virusList);
                    print_data_for_country_based_on_age(country, p,vname,date,120, 60, countriesTable,virusList);
                }
            }
        }
        else if (!strcmp(cmd, "insertCitizenRecord"))
        {
            // read from stdin
            id = read_from_stdin(flag);
            fname = read_from_stdin(flag);
            lname = read_from_stdin(flag);
            country = read_from_stdin(flag);
            age = atoi(read_from_stdin(flag));
            vname = read_from_stdin(flag);
            state = read_from_stdin(flag);

            // if flag is 0 there is more to read from stdin
            if(*flag == 0)
                date = read_from_stdin(flag);
            else
                date = NULL;
            // create citizen 
            Citizen m = create_citizen(id, fname, lname, country, age, vname);
            if(strcmp(state, "YES"))
                set_citizen_state(m,0);
            else
                set_citizen_state(m,1);
            set_citizen_date(m, date);

            // if citizen doesn't exist in citizens' table, insert it
            HashNode temp = table_find_node(citizenTable, get_id(m));
            if(temp == NULL)
                table_insert(citizenTable, get_id(m), m);
            // if country doesn't exist in countries' table, insert it
            temp = table_find_node(countriesTable, country);
            if(temp == NULL)
            {
                // create country's tree and add the citizen
                Tree t = tree_create(compare_date);
                tree_insert(t,m);
                table_insert(countriesTable, country, t);
            }
            else
            {
                // check if the citizen exists in country's tree
                // if not, insert it to the tree
                if(tree_find(table_get_value(countriesTable,temp), m) == NULL)
                    tree_insert(table_get_value(countriesTable,temp), m);

            }
            alreadyVaccinated(m, virusList, bloomsize);
        }
        else if(!strcmp(cmd, "vaccinateNow"))
        {
            // read from stdin
            id = read_from_stdin(flag);
            fname = read_from_stdin(flag);
            lname = read_from_stdin(flag);
            country = read_from_stdin(flag);
            age = atoi(read_from_stdin(flag));
            vname = read_from_stdin(flag);

            Citizen m = create_citizen(id, fname, lname, country, age, vname);
            set_citizen_state(m, 1);
            set_citizen_date(m, today_date);

            // if citizen doesn't exist in citizens' table, insert it
            HashNode n = table_find_node(citizenTable, id);
            if(n == NULL)
                table_insert(citizenTable, id, m);
            
            // if country doesn't exist in countries' table, insert it
            n = table_find_node(countriesTable, country);
            if(n == NULL)
            {
                // create country's tree and add the citizen
                Tree t = tree_create(compare_date);
                tree_insert(t,m);
                table_insert(countriesTable, country, t);
            }
            else
            {
                // check if the citizen exists in country's tree
                // if not, insert it to the tree
                if(tree_find(table_get_value(countriesTable,n), m) == NULL)
                    tree_insert(table_get_value(countriesTable,n), m);

            }
            vaccinate_now(virusList, m,bloomsize);
        }
        else if (!strcmp(cmd, "listnonVaccinatedPersons"))
        {
            vname = read_from_stdin(flag);
            get_non_vaccinated(virusList, vname);
        }
        else if(!strcmp(cmd, "exit"))
        {
            // free all the allocated memory
            for(HashNode n = table_first_node(countriesTable); n != NULL; n = table_next_node(countriesTable,n) )
            {
                Tree t = table_get_value(countriesTable, n);
                destroy_tree(t);
            }
            viruslist_delete(virusList);   /* calls virus_delete on each entry, then frees list */
            table_delete(countriesTable);
            table_delete(citizenTable);
            free(flag);
            fclose(fp);
            return 0;
        }
        else
            printf("Not valid command, please try again\n");
        
    }

    return 0;
}
