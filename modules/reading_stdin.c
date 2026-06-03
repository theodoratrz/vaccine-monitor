#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "reading_stdin.h"

/*
 * Reads a whitespace/newline-delimited token from stdin.
 * Sets *flag to 1 when a newline is encountered (end of line).
 * Caller is responsible for freeing the returned string.
 */
char *read_from_stdin(int *flag)
{
    int c;
    size_t len = 0;
    char *result = malloc(1);
    if (result == NULL) {
        perror("malloc");
        exit(1);
    }
    result[0] = '\0';

    if (*flag == 1)   /* reset flag from previous newline */
        *flag = 0;

    while ((c = getchar()) != ' ') {
        if (c == '\n' || c == EOF) {
            *flag = 1;
            break;
        }
        char *tmp = realloc(result, len + 2); /* +1 for char, +1 for '\0' */
        if (tmp == NULL) {
            perror("realloc");
            free(result);
            exit(1);
        }
        result = tmp;
        result[len]     = (char)c;
        result[len + 1] = '\0';
        len++;
    }

    return result;
}
