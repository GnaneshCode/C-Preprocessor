
#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Maximum limits for macro storage */
#define MAX_MACROS 100
#define MAX_NAME 64
#define MAX_PARAMS 10

/*
    Structure: macro
    Purpose: Stores the details of a macro, including its name,
             type, parameters and replacement text.
*/

struct macro
{
    char name[MAX_NAME];
    int is_function;
    int param_count;
    char params[MAX_PARAMS][MAX_NAME];
    char *replacement;
};

/*
    Structure: macro_table
    Purpose: Maintains an array of macros and tracks
             the number of macros currently stored.
*/

struct macro_table
{
    struct macro macros[MAX_MACROS];
    int count;
};

#endif
