#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "VirusData.h"
#include "Hashtable.h"
#include "BST.h"

// struct to pair the name of a virus with the skip lists and bloom filter
struct virus_data
{
    char* name;
    BloomFilter filter;
    SkipList vaccinated;
    SkipList non_vaccinated;
};

// create the struct and initialize it
Virus create_virusData(char* name , int bloomsize)
{
    Virus vir = malloc(sizeof(struct virus_data));
    if(vir == NULL)
    {
        perror("Malloc");
        exit(1);
    }
    vir->vaccinated = skiplist_create();
    vir->non_vaccinated = skiplist_create();
    vir->name = malloc(strlen(name)+1);
    strcpy(vir->name, name);
    vir->filter = bloomfilter_create(bloomsize);
    
    return vir;
}

// delete all the data members of the struct, 
//but not the struct itself(this will be done from the ADT the struct is inserted)
void virus_delete(Virus v)
{
    if (v == NULL)
        return;
    bloomfilter_destroy(v->filter);
    skiplist_destroy(v->vaccinated);
    skiplist_destroy(v->non_vaccinated);
    free(v->name);
    free(v);
}

char* virus_getName(Virus v)
{
    return v->name;
}

// insert citizen in the right skip list 
// if the citizen is vaccinated(state=1), insert in bloom filter
void virus_insert_citizen(Virus v ,Citizen c)
{
    if(get_state(c))
    {
        bloomfilter_insert(v->filter, get_id(c));
        skiplist_insert(v->vaccinated, atoi(get_id(c)), c);
    }
    else
        skiplist_insert(v->non_vaccinated, atoi(get_id(c)), c);   
}

// print data
void virus_print(Virus v)
{
    printf("Virus with name: %s \n", v->name);
    printf("Vaccinated people: ");
 
    skiplist_print(v->vaccinated);
    printf("\nNon vaccinated people: ");

    skiplist_print(v->non_vaccinated);
    printf("\n");
}

// find the virus in the virus List
Virus virus_find(List list, char* name)
{
    if(get_list_size(list) == 0)
        return NULL;
    for(LNode node = list_first_node(list); node != NULL; node = list_node_next(list, node))
    {
        Virus v = list_get_value(list, node);
        if(!strcmp(v->name,name))
            return v;
    }
    return NULL;
}

// Helper functions that are used in the prompt

// check if citizen exists in virus' bloom filter
// bloom filter gives negative propability -> if citizen doesn't exist return NOT
// in any other case maybe exists, maybe not
void citizenIsVaccinatedBloom(List list, Citizen c)
{
    Virus vir = virus_find(list, get_virus(c));
    if(bloomfilter_check_element(vir->filter, get_id(c)))
        printf("MAYBE\n");
    else
        printf("NOT VACCINATED\n");
}

// check if citizen is vaccinated, by checking the virus' skip lists
void citizenIsVaccinated(List list, Citizen c, char* vname)
{
    Virus vir = virus_find(list, vname);
    if(vir == NULL)
        printf("Virus doesn't exist\n");
    else
    {   
        SkipNode node = skiplist_findNode(vir->vaccinated, atoi(get_id(c)));
        if(node == NULL)
            printf("NOT VACCINATED\n");
        else
            printf("VACCINATED ON %s\n", get_date(c));
    }
    
}

// function that prints data for a citizen
// (for every virus, if citizen is vaccinated or not)
void citizenVaccinatedForEveryVirus(List list, Citizen c)
{
    for(LNode node = list_first_node(list); node != NULL; node = list_node_next(list,node))
    {
        Virus vir = list_get_value(list, node);
        SkipNode n = skiplist_findNode(vir->vaccinated, atoi(get_id(c)));
        if(n != NULL)
        {
            Citizen temp = skiplist_getNodeValue(vir->vaccinated, n);
            printf("%s YES %s\n", get_virus(temp), get_date(temp));
        }
        else
            printf("%s NO\n", vir->name);
    }
}

// change the status of a citizen to vaccinated for this virus
// add him in the right skip list(remove it from non_vaccinated if needed)
// if citizen is already vaccinated print the date
void vaccinate_now(List virusList, Citizen c, int bsize)
{
    Virus vir = virus_find(virusList, get_virus(c));
    // check if virus exists in viruses list or not
    if(vir != NULL)
    {
        SkipNode node;
        node = skiplist_findNode(vir->vaccinated, atoi(get_id(c)));
        if(node != NULL)
            printf("ERROR: Citizen %s ALREADY VACCINATED ON %s\n", get_id(c), get_date((c)));
        else
        {
            int a = atoi(get_id(c));
            skiplist_insert(vir->vaccinated,a , c);
            node = skiplist_findNode(vir->non_vaccinated, atoi(get_id(c)));
            
            // if citizen exists in non_vaccinated , we have to remove it
            if(node != NULL)
                skiplist_remove(vir->non_vaccinated, atoi(get_id(c)));
            else
                bloomfilter_insert(vir->filter, get_id(c));
        }
        
    }
    else
    {
        vir = create_virusData(get_virus(c), bsize);
        virus_insert_citizen(vir, c);
    }
}

// check if citizen is vaccinated
// if citizen state is YES , check if is already vaccinated
// if he is in non_vaccinated remove it
// if the virus doesn't exist in the list, add it
void alreadyVaccinated(Citizen c, List virusList, int bsize)
{
    Virus vir = virus_find(virusList, get_virus(c));
    if(vir != NULL)
    {
        SkipNode node;
        if(get_state(c))
        {
            node = skiplist_findNode(vir->vaccinated, atoi(get_id(c)));
            if(node != NULL)
                printf("ERROR: Citizen %s ALREADY VACCINATED ON %s\n", get_id(c), get_date((c)));
            else
            {
                node = skiplist_findNode(vir->non_vaccinated,  atoi(get_id(c)));
                if(node != NULL)
                    skiplist_remove(vir->non_vaccinated, atoi(get_id(c)));
                else
                    bloomfilter_insert(vir->filter, get_id(c));
                skiplist_insert(vir->vaccinated,atoi(get_id(c)), c);
            }
        }
        else
        {
            node = skiplist_findNode(vir->non_vaccinated, atoi(get_id(c)));
            if(node == NULL)
            {
                skiplist_insert(vir->non_vaccinated,atoi(get_id(c)), c);
            }
        }
    }
    else
    {
        vir = create_virusData(get_virus(c), bsize);
        virus_insert_citizen(vir, c);
    }
}

// iterate the non vaccinated list and print the citizen that 
// are no vaccinated to "virus"
void get_non_vaccinated(List virusList, char* vname)
{
    Virus vir = virus_find(virusList, vname);
    if(vir != NULL)
    {
        
        for(SkipNode node = skiplist_getNextNode(vir->non_vaccinated, skiplist_getHead(vir->non_vaccinated)); node != NULL; node = skiplist_getNextNode(vir->non_vaccinated, node))
        {
            Citizen c = skiplist_getNodeValue(vir->non_vaccinated,node);
            printf("%s %s %s %s %d\n", get_id(c), get_firstname(c), get_lastname(c), get_country(c), get_age(c));
        }
    }

}

// reuturn the sum of not vaccinated people (needed to compute the sum of population)
int get_non_vaccinatedForCountry(List virusList, char* vname, char* country)
{
    int count = 0;
    Virus vir = virus_find(virusList, vname);
    if(vir != NULL)
    {
        for(SkipNode node = skiplist_getNextNode(vir->non_vaccinated, skiplist_getHead(vir->non_vaccinated)); node != NULL; node = skiplist_getNextNode(vir->non_vaccinated, node))
        {
            Citizen c = skiplist_getNodeValue(vir->non_vaccinated,node);
            if(!strcmp(get_country(c), country))
                count++;
        }
    }

    return count;
}

// print the data for a country(sum of vaccinated and vaccination rate)
void print_data_for_country(char* vname, char* country, char* date1, char* date2, HashTable table, List virusList)
{
    printf("%s %s ", country, vname);
    int count = 0;
    HashNode node = table_find_node(table, country);
    if (node != NULL) {
        tree_countElements(tree_root(table_get_value(table, node)), date2, date1, vname, compare_date, &count);
        printf("%d ", count);

        int non_vac = get_non_vaccinatedForCountry(virusList, vname, country);
        int sum = non_vac + tree_size(table_get_value(table, node));
        printf("%1.2f", count / (float)sum);
        putchar('%');
        printf("\n");
    } else {
        printf("0 0%%\n");
    }
}

void print_data_for_country_based_on_age(char* vname, char* country, char* date1, char* date2, int upp_age, int low_age, HashTable table, List virusList)
{
    printf("%s %s ", country, vname);
    int count = 0;
    HashNode node = table_find_node(table, country);
    if (low_age == 60)
        printf("%d+ ", low_age);
    else
        printf("%d - %d ", low_age, upp_age);
    if (node != NULL) {
        tree_countElementsByAge(tree_root(table_get_value(table, node)), date2, date1, upp_age, low_age, vname, compare_date, &count);
        printf("%d ", count);

        int non_vac = get_non_vaccinatedForCountry(virusList, vname, country);
        int sum = non_vac + tree_size(table_get_value(table, node));
        printf("%1.2f", count / (float)sum);
        putchar('%');
        printf("\n");
    } else {
        printf("0 0%%\n");
    }
}