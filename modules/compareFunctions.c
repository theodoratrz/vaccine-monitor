#include "compareFunctions.h"
#include "VirusData.h"
#include "Citizen.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int compare_virus(ptr v1, ptr v2)
{
    return strcmp(virus_getName((Virus)v1), virus_getName((Virus)v2));
}

int compare_citizen(Citizen c1, Citizen c2)
{
    if (strcmp(get_id(c1),        get_id(c2)))        return -1;
    if (get_age(c1)             != get_age(c2))        return -1;
    if (strcmp(get_firstname(c1), get_firstname(c2)))  return -1;
    if (strcmp(get_lastname(c1),  get_lastname(c2)))   return -1;
    if (strcmp(get_country(c1),   get_country(c2)))    return -1;
    if (get_state(c1)           != get_state(c2))      return -1;
    if (strcmp(get_date(c1),      get_date(c2)))       return -1;
    if (strcmp(get_virus(c1),     get_virus(c2)))      return -1;
    return 0;
}

int compare_citizenID(ptr c1, ptr c2)
{
    return strcmp(get_id((Citizen)c1), get_id((Citizen)c2));
}

int compare_citizenDate(ptr c1, ptr c2)
{
    return strcmp(get_date((Citizen)c1), get_date((Citizen)c2));
}

int compare_strings(ptr str1, ptr str2)
{
    return strcmp((const char *)str1, (const char *)str2);
}

/*
 * Compare two dates in DD-MM-YYYY format.
 * Returns negative / zero / positive (like strcmp).
 * Uses sscanf instead of manual char-by-char parsing.
 */
int compare_date(ptr str1, ptr str2)
{
    const char *d1 = (const char *)str1;
    const char *d2 = (const char *)str2;

    int day1, mon1, year1;
    int day2, mon2, year2;

    if (sscanf(d1, "%d-%d-%d", &day1, &mon1, &year1) != 3 ||
        sscanf(d2, "%d-%d-%d", &day2, &mon2, &year2) != 3) {
        fprintf(stderr, "compare_date: invalid date format\n");
        return 0;
    }

    if (year1 != year2) return year1 - year2;
    if (mon1  != mon2)  return mon1  - mon2;
    return day1 - day2;
}
