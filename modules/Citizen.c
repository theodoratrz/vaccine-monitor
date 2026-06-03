#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Citizen.h"

// struct to store citizen information
struct citizen
{
    char* citizenID;
    char* firstName;
    char* lastName;
    char* country;
    char* virus;
    char* date;
    int state;
    int age;
};

// create and initialize the citizen
Citizen create_citizen(char* id, char* name, char* surname, char* country, int age, char* vname)
{
    Citizen s = malloc(sizeof(*s));         // allocate memory for the citizen

    if(s == NULL)                           // check if the memory was successfully allocated
    {
        printf("Memory not allocated\n");
        exit(1);
    }

    s->citizenID=malloc(strlen(id)+1);
    strcpy(s->citizenID,id);                      // initialize values
    s->firstName=malloc(strlen(name)+1);
    strcpy(s->firstName,name); 
    s->lastName=malloc(strlen(surname)+1);
    strcpy(s->lastName,surname); 
    s->country=malloc(strlen(country)+1);
    strcpy(s->country,country); 
    s->age = age;
    s->virus=malloc(strlen(vname)+1);
    strcpy(s->virus,vname); 
    s->date = malloc(sizeof(char)*11);
    s->date[0] = '\0';

    return s;
}

// returns citizen id
char* get_id(Citizen s)
{
    return s->citizenID;
}

// returns citizen first name
char* get_firstname(Citizen s)
{
    return s->firstName;
}

// returns citizen last name
char* get_lastname(Citizen s)
{
    return s->lastName;
}

// returns citizen country
char* get_country(Citizen s)
{
    return s->country;
}

// returns citizen virus
char* get_virus(Citizen s)
{
    return s->virus;
}

// returns citizen state
int get_state(Citizen s)
{
    return s->state;
}

// returns citizen age
int get_age(Citizen s)
{
    return s->age;
}

// returns citizen date
char* get_date(Citizen s)
{
    return s->date;
}

void delete_citizen(Citizen s)
{
    free(s->citizenID);
    free(s->country);
    free(s->firstName);
    free(s->lastName);
    free(s->virus);
    free(s->date);
    free(s);
}

void print_citizen(Citizen s)
{
    printf("%s %s %s %s %d %s %d %s\n", s->citizenID, s->firstName, s->lastName, s->country, s->age, s->virus, s->state, s->date);
}

void set_citizen_state(Citizen c, int state)
{
    if(c != NULL)
    {
        c->state = state;
    }
}

// set citizen date to "date"
void set_citizen_date(Citizen c, char* date)
{
    if((c != NULL) && (c->state) && (date != NULL))
    {
        strcpy(c->date,date);
    }
}