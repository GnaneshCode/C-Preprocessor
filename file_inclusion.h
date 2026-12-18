
/*
    File: file_inclusion.h
    Purpose: Contains the function declaration for file processing
             and header file inclusion.
*/

#ifndef FILE_INCLUSION_H
#define FILE_INCLUSION_H

#include "preprocessor.h"

/* Processes a source file and handles its directives */
int process_file(const char *filename, FILE *output,
                 struct macro_table *table);

#endif
