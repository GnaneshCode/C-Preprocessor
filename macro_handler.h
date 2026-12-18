
/*
    File: macro_handler.h
    Purpose: Contains function declarations for macro definition
             and macro expansion.
*/

#ifndef MACRO_HANDLER_H
#define MACRO_HANDLER_H

#include "preprocessor.h"

/* Adds a macro definition to the macro table */
int add_macro(struct macro_table *table, const char *line);

/* Expands macros in the given source line */
char *expand_macros(const char *line, struct macro_table *table);

#endif
