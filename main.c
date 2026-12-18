
/*
    File: main.c
    Purpose: Accepts the input C filename, performs preprocessing
             and generates the output file with .i extension.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "preprocessor.h"
#include "file_inclusion.h"

/*
    Function: main
    Purpose: Validates command-line arguments, creates the output
             filename, calls the preprocessing function and
             releases allocated memory.
*/

int main(int argc, char *argv[])
{
    FILE *output;
    struct macro_table table = {0};
    char output_filename[512];
    char *extension;
    int i;
    int status;

    /* Check whether the input filename is provided */
    if(argc != 2)
    {
        printf("Usage: mypreprocessor inputfile.c\n");
        return 1;
    }

    /* Check whether the filename fits in the output buffer */
    if(strlen(argv[1]) + 3 > sizeof(output_filename))
    {
        printf("Filename is too long!\n");
        return 1;
    }

    strcpy(output_filename, argv[1]);

    /* Remove the existing extension from the filename */
    extension = strrchr(output_filename, '.');

    if(extension != NULL)
    {
        char *slash1 = strrchr(output_filename, '/');
        char *slash2 = strrchr(output_filename, '\\');

        if(slash1 != NULL && (slash2 == NULL || slash1 > slash2))
        {
            slash2 = slash1;
        }

        if(slash2 == NULL || extension > slash2)
        {
            *extension = '\0';
        }
    }

    /* Append .i extension to generate the output filename */
    strcat(output_filename, ".i");

    /* Create the output file */
    output = fopen(output_filename, "w");

    if(output == NULL)
    {
        printf("Unable to create output file!\n");
        return 1;
    }

    /* Perform preprocessing on the input file */
    status = process_file(argv[1], output, &table);

    fclose(output);

    /* Release dynamically allocated macro replacement strings */
    for(i = 0; i < table.count; i++)
    {
        free(table.macros[i].replacement);
    }

    /* Remove the output file if preprocessing fails */
    if(status == 0)
    {
        remove(output_filename);
        printf("Preprocessing failed!\n");
        return 1;
    }

    printf("Preprocessing completed successfully!\n");
    printf("Output file: %s\n", output_filename);

    return 0;
}
