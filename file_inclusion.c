
/*
    File: file_inclusion.c
    Purpose: Processes the input C file by removing comments,
             handling file inclusion, processing macro definitions
             and expanding macros.
*/

#include "file_inclusion.h"
#include "comment_removal.h"
#include "macro_handler.h"

/*
    Function: is_directive
    Purpose: Checks whether the given line starts with
             the specified preprocessor directive.
*/

static int is_directive(const char *line, const char *directive)
{
    /* Skip leading spaces and tabs */
    while(*line == ' ' || *line == '\t')
    {
        line++;
    }

    if(strncmp(line, directive, strlen(directive)) == 0)
    {
        line += strlen(directive);

        if(*line == ' ' || *line == '\t' || *line == '\0' ||
           *line == '\n')
        {
            return 1;
        }
    }

    return 0;
}

/*
    Function: read_file
    Purpose: Reads the complete contents of a file and
             returns a dynamically allocated string.
*/

static char *read_file(const char *filename)
{
    FILE *fp;
    char *source;
    long file_size;
    size_t bytes_read;

    fp = fopen(filename, "rb");

    if(fp == NULL)
    {
        printf("Error opening file: %s\n", filename);
        return NULL;
    }

    /* Move to the end of the file to determine its size */
    if(fseek(fp, 0, SEEK_END) != 0)
    {
        fclose(fp);
        return NULL;
    }

    file_size = ftell(fp);

    if(file_size < 0)
    {
        fclose(fp);
        return NULL;
    }

    rewind(fp);

    /* Allocate memory based on the file size */
    source = malloc((size_t)file_size + 1);

    if(source == NULL)
    {
        fclose(fp);
        return NULL;
    }

    /* Read the complete file contents */
    bytes_read = fread(source, 1, (size_t)file_size, fp);

    if(bytes_read != (size_t)file_size)
    {
        free(source);
        fclose(fp);
        return NULL;
    }

    source[bytes_read] = '\0';

    fclose(fp);

    return source;
}

/*
    Function: process_file
    Purpose: Processes the input file by removing comments,
             handling include directives, storing macro
             definitions and expanding macros.

    Return: 1 on success and 0 on failure.
*/

int process_file(const char *filename, FILE *output,
                 struct macro_table *table)
{
    char *source;
    char *cleaned_source;
    char *line;
    char *expanded;
    char included_file[256];
    char *start;
    char *end;
    size_t line_length;
    int status = 1;

    /* Read the input file */
    source = read_file(filename);

    if(source == NULL)
    {
        return 0;
    }

    /* Remove comments from the source code */
    cleaned_source = remove_comments(source);

    free(source);

    if(cleaned_source == NULL)
    {
        return 0;
    }

    start = cleaned_source;

    /* Process the source code line by line */
    while(*start != '\0')
    {
        end = strchr(start, '\n');

        if(end != NULL)
        {
            line_length = end - start + 1;
        }
        else
        {
            line_length = strlen(start);
        }

        /* Allocate memory for the current line */
        line = malloc(line_length + 1);

        if(line == NULL)
        {
            status = 0;
            break;
        }

        memcpy(line, start, line_length);
        line[line_length] = '\0';

        /* Handle file inclusion directives */
        if(is_directive(line, "#include"))
        {
            included_file[0] = '\0';

            if(sscanf(line, " # include \"%255[^\"]\"",
                      included_file) == 1 ||
               sscanf(line, " # include <%255[^>]>",
                      included_file) == 1)
            {
                /*
                    Process the included file recursively
                    using the same macro table.
                */
                if(process_file(included_file, output, table) == 0)
                {
                    status = 0;
                    free(line);
                    break;
                }
            }
            else
            {
                printf("Invalid include directive!\n");
                status = 0;
                free(line);
                break;
            }
        }

        /* Handle macro definition directives */
        else if(is_directive(line, "#define"))
        {
            if(add_macro(table, line) == 0)
            {
                printf("Unable to process macro definition!\n");
                status = 0;
                free(line);
                break;
            }
        }

        /* Expand macros in normal source code */
        else
        {
            expanded = expand_macros(line, table);

            if(expanded == NULL)
            {
                status = 0;
                free(line);
                break;
            }

            /* Write the expanded line to the output file */
            if(fputs(expanded, output) == EOF)
            {
                status = 0;
                free(expanded);
                free(line);
                break;
            }

            free(expanded);
        }

        free(line);

        if(end == NULL)
        {
            break;
        }

        start = end + 1;
    }

    /* Release dynamically allocated source memory */
    free(cleaned_source);

    return status;
}
