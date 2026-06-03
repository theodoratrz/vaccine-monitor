#ifndef CITIZEN_H
#define CITIZEN_H

typedef struct citizen* Citizen;

Citizen create_citizen(char*, char*, char*, char*, int, char*);

char* get_id(Citizen);

char* get_firstname(Citizen);

char* get_lastname(Citizen);

char* get_country(Citizen);

char* get_virus(Citizen);

int get_state(Citizen);

int get_age(Citizen);

char* get_date(Citizen);

void delete_citizen(Citizen);

void print_citizen(Citizen);

void set_citizen_date(Citizen, char*);

void set_citizen_state(Citizen, int);

#endif