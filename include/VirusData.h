#ifndef VIRUS_DATA_H
#define VIRUS_DATA_H

#include "Skippedlist.h"
#include "Bloom_filter.h"
#include "Citizen.h"
#include "List.h"
#include "Hashtable.h"
typedef struct virus_data* Virus;

Virus create_virusData(char* name, int bloomsize);
void virus_insert_citizen(Virus v ,Citizen c);
void citizenIsVaccinatedBloom(List, Citizen);
void citizenIsVaccinated(List, Citizen,char* );
void citizenVaccinatedForEveryVirus(List list, Citizen c);
void alreadyVaccinated(Citizen c, List virusList, int size);
void vaccinate_now(List list, Citizen c, int size);
void get_non_vaccinated(List virusList, char* vname);
int get_non_vaccinatedForCountry(List virusList, char* vname, char*);
Virus virus_find(List list, char* name);
void virus_print(Virus v);
char* virus_getName(Virus v);
void print_data_for_country(char* vname, char* country, char* date1, char* date2, HashTable table,List);
void print_data_for_every_country(char* vname, char* country, char* date1, char* date2, HashTable table);
void virus_delete(Virus v);
void print_data_for_country_based_on_age(char* vname, char* country, char*, char*, int , int, HashTable table,List);

#endif