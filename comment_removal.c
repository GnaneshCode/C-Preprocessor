
/*
    File: comment_removal.c
    Purpose: Removes single-line and multi-line comments
             from the given C source code while preserving
             strings, character literals and newline characters.
*/

#include "comment_removal.h"

/*
    Function: remove_comments
    Purpose: Removes comments from the source code using
             different states to identify comments, strings
             and character literals.

    Return: Dynamically allocated string without comments.
*/

char *remove_comments(const char *source)
{
    char *result;
    char *destination;

    /*
        State values:
        0 - Normal state
        1 - String literal state
        2 - Character literal state
        3 - Single-line comment state
        4 - Multi-line comment state
    */
    int state = 0;

    /* Allocate memory for the resulting source code */
    result = malloc(strlen(source) + 1);

    if(result == NULL)
    {
        return NULL;
    }

    destination = result;

    while(*source != '\0')
    {
        /* NORMAL STATE */
        if(state == 0)
        {
            if(*source == '/' && *(source + 1) == '/')
            {
                state = 3;
                source += 2;
            }
            else if(*source == '/' && *(source + 1) == '*')
            {
                state = 4;
                source += 2;
            }
            else if(*source == '"')
            {
                *destination = *source;
                destination++;
                source++;
                state = 1;
            }
            else if(*source == '\'')
            {
                *destination = *source;
                destination++;
                source++;
                state = 2;
            }
            else
            {
                *destination = *source;
                destination++;
                source++;
            }
        }

        /* STRING STATE - Preserve all characters inside strings */
        else if(state == 1)
        {
            *destination = *source;
            destination++;

            /* Handle escape sequences inside string literals */
            if(*source == '\\' && *(source + 1) != '\0')
            {
                source++;
                *destination = *source;
                destination++;
            }
            else if(*source == '"')
            {
                state = 0;
            }

            source++;
        }

        /* CHARACTER STATE - Preserve character literals */
        else if(state == 2)
        {
            *destination = *source;
            destination++;

            /* Handle escape sequences inside character literals */
            if(*source == '\\' && *(source + 1) != '\0')
            {
                source++;
                *destination = *source;
                destination++;
            }
            else if(*source == '\'')
            {
                state = 0;
            }

            source++;
        }

        /* SINGLE-LINE COMMENT STATE */
        else if(state == 3)
        {
            /* Resume normal state after encountering a newline */
            if(*source == '\n')
            {
                *destination = *source;
                destination++;
                source++;
                state = 0;
            }
            else
            {
                source++;
            }
        }

        /* MULTI-LINE COMMENT STATE */
        else if(state == 4)
        {
            /* Exit comment state when closing delimiter is found */
            if(*source == '*' && *(source + 1) == '/')
            {
                source += 2;
                state = 0;
            }
            else
            {
                /* Preserve newlines to maintain source structure */
                if(*source == '\n')
                {
                    *destination = '\n';
                    destination++;
                }

                source++;
            }
        }
    }

    /* Terminate the resulting string */
    *destination = '\0';

    return result;
}
