#ifndef COMPARE_FUNCTIONS_H
#define COMPARE_FUNCTIONS_H

#include "Citizen.h"
typedef void* ptr;
typedef int (*compare_function)(ptr a, ptr b);

int compare_virus(ptr v1, ptr v2);
int compare_citizen(Citizen c1, Citizen c2);
int compare_citizenID(ptr c1, ptr c2);
int compare_strings(ptr str1, ptr str2);
int compare_citizenDate(ptr c1, ptr c2);
int compare_date(ptr str1, ptr str2);

#endif