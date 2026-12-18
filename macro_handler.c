
/*
    File: macro_handler.c
    Purpose: Handles macro definition, parameter substitution
             and macro expansion.
*/

#include "macro_handler.h"

#define MAX_EXPANSION_DEPTH 32

/* Checks whether a character is an alphabet */
static int is_alpha(char ch)
{
    if((ch >= 'A' && ch <= 'Z') ||
       (ch >= 'a' && ch <= 'z'))
    {
        return 1;
    }

    return 0;
}

/* Checks whether a character is a digit */
static int is_digit(char ch)
{
    if(ch >= '0' && ch <= '9')
    {
        return 1;
    }

    return 0;
}

/* Checks whether a character is an alphabet, digit or underscore */
static int is_alnum(char ch)
{
    if(is_alpha(ch) || is_digit(ch) || ch == '_')
    {
        return 1;
    }

    return 0;
}

/* Copies a string into dynamically allocated memory */
static char *copy_string(const char *source)
{
    char *result;

    result = malloc(strlen(source) + 1);

    if(result == NULL)
    {
        return NULL;
    }

    strcpy(result, source);

    return result;
}

/* Removes leading and trailing spaces and tabs */
static void trim_spaces(char *str)
{
    int i = 0;
    int j = 0;

    while(str[i] == ' ' || str[i] == '\t')
    {
        i++;
    }

    while(str[i] != '\0')
    {
        str[j] = str[i];
        i++;
        j++;
    }

    str[j] = '\0';

    while(j > 0 && (str[j - 1] == ' ' || str[j - 1] == '\t'))
    {
        str[j - 1] = '\0';
        j--;
    }
}

/* Appends text to a dynamically allocated string */
static int append_text(char **result, size_t *length,
                       size_t *capacity, const char *text)
{
    size_t text_length;
    size_t needed;
    size_t new_capacity;
    char *temp;

    text_length = strlen(text);

    if(text_length > (size_t)-1 - *length - 1)
    {
        return 0;
    }

    needed = *length + text_length + 1;

    if(needed > *capacity)
    {
        new_capacity = *capacity;

        while(new_capacity < needed)
        {
            if(new_capacity > (size_t)-1 / 2)
            {
                new_capacity = needed;
                break;
            }

            new_capacity *= 2;
        }

        temp = realloc(*result, new_capacity);

        if(temp == NULL)
        {
            return 0;
        }

        *result = temp;
        *capacity = new_capacity;
    }

    memcpy(*result + *length, text, text_length + 1);

    *length += text_length;

    return 1;
}

/* Appends a specified number of characters to a string */
static int append_n(char **result, size_t *length,
                    size_t *capacity, const char *text,
                    size_t count)
{
    size_t needed;
    size_t new_capacity;
    char *temp;

    if(count > (size_t)-1 - *length - 1)
    {
        return 0;
    }

    needed = *length + count + 1;

    if(needed > *capacity)
    {
        new_capacity = *capacity;

        while(new_capacity < needed)
        {
            if(new_capacity > (size_t)-1 / 2)
            {
                new_capacity = needed;
                break;
            }

            new_capacity *= 2;
        }

        temp = realloc(*result, new_capacity);

        if(temp == NULL)
        {
            return 0;
        }

        *result = temp;
        *capacity = new_capacity;
    }

    memcpy(*result + *length, text, count);

    *length += count;
    (*result)[*length] = '\0';

    return 1;
}

/* Adds a macro definition to the macro table */
int add_macro(struct macro_table *table, const char *line)
{
    struct macro *ptr;
    char name[MAX_NAME];
    char params[MAX_PARAMS][MAX_NAME];
    char *replacement;
    const char *source;
    int i;
    int j;
    int param_count = 0;
    int is_function = 0;

    source = line;

    while(*source == ' ' || *source == '\t')
    {
        source++;
    }

    if(strncmp(source, "#define", 7) != 0)
    {
        return 0;
    }

    source += 7;

    if(*source != ' ' && *source != '\t')
    {
        return 0;
    }

    while(*source == ' ' || *source == '\t')
    {
        source++;
    }

    i = 0;

    if(!is_alpha(*source) && *source != '_')
    {
        return 0;
    }

    while(is_alnum(*source))
    {
        if(i >= MAX_NAME - 1)
        {
            return 0;
        }

        name[i] = *source;
        i++;
        source++;
    }

    name[i] = '\0';

    if(*source == '(')
    {
        is_function = 1;
        source++;

        while(*source != ')' && *source != '\0')
        {
            while(*source == ' ' || *source == '\t' || *source == ',')
            {
                source++;
            }

            if(*source == ')')
            {
                break;
            }

            if(param_count >= MAX_PARAMS)
            {
                return 0;
            }

            if(!is_alpha(*source) && *source != '_')
            {
                return 0;
            }

            j = 0;

            while(is_alnum(*source))
            {
                if(j >= MAX_NAME - 1)
                {
                    return 0;
                }

                params[param_count][j] = *source;
                j++;
                source++;
            }

            params[param_count][j] = '\0';

            param_count++;
        }

        if(*source != ')')
        {
            return 0;
        }

        source++;
    }

    while(*source == ' ' || *source == '\t')
    {
        source++;
    }

    replacement = copy_string(source);

    if(replacement == NULL)
    {
        return 0;
    }

    /* Remove the newline read by fgets from the macro replacement */
    i = strlen(replacement);

    while(i > 0 && (replacement[i - 1] == '\n' ||
                    replacement[i - 1] == '\r'))
    {
        replacement[i - 1] = '\0';
        i--;
    }

    ptr = NULL;

    for(i = 0; i < table->count; i++)
    {
        if(strcmp(table->macros[i].name, name) == 0)
        {
            ptr = &table->macros[i];
            break;
        }
    }

    if(ptr == NULL)
    {
        if(table->count >= MAX_MACROS)
        {
            free(replacement);
            return 0;
        }

        ptr = &table->macros[table->count];
        table->count++;
    }
    else
    {
        free(ptr->replacement);
    }

    strcpy(ptr->name, name);

    ptr->is_function = is_function;
    ptr->param_count = param_count;

    for(i = 0; i < param_count; i++)
    {
        strcpy(ptr->params[i], params[i]);
    }

    ptr->replacement = replacement;

    return 1;
}

/* Replaces macro parameters with their corresponding arguments */
static char *substitute_parameters(struct macro *ptr,
                                   char args[MAX_PARAMS][256])
{
    char *result;
    const char *source;
    const char *start;
    size_t length = 0;
    size_t capacity = 1024;
    size_t word_length;
    int j;
    int found;
    char quote;

    result = malloc(capacity);

    if(result == NULL)
    {
        return NULL;
    }

    result[0] = '\0';

    source = ptr->replacement;

    while(*source != '\0')
    {
        /* Preserve string and character literals */
        if(*source == '"' || *source == '\'')
        {
            quote = *source;

            if(!append_n(&result, &length, &capacity, source, 1))
            {
                free(result);
                return NULL;
            }

            source++;

            while(*source != '\0')
            {
                if(!append_n(&result, &length, &capacity, source, 1))
                {
                    free(result);
                    return NULL;
                }

                if(*source == '\\')
                {
                    source++;

                    if(*source != '\0')
                    {
                        if(!append_n(&result, &length, &capacity,
                                     source, 1))
                        {
                            free(result);
                            return NULL;
                        }

                        source++;
                    }
                }
                else if(*source == quote)
                {
                    source++;
                    break;
                }
                else
                {
                    source++;
                }
            }
        }
        else if(is_alpha(*source) || *source == '_')
        {
            start = source;

            while(is_alnum(*source))
            {
                source++;
            }

            word_length = source - start;
            found = 0;

            for(j = 0; j < ptr->param_count; j++)
            {
                if(strlen(ptr->params[j]) == word_length &&
                   strncmp(start, ptr->params[j], word_length) == 0)
                {
                    if(!append_text(&result, &length, &capacity, args[j]))
                    {
                        free(result);
                        return NULL;
                    }

                    found = 1;
                    break;
                }
            }

            if(found == 0)
            {
                if(!append_n(&result, &length, &capacity,
                             start, word_length))
                {
                    free(result);
                    return NULL;
                }
            }
        }
        else
        {
            if(!append_n(&result, &length, &capacity, source, 1))
            {
                free(result);
                return NULL;
            }

            source++;
        }
    }

    return result;
}

/* Reads arguments from a function-like macro invocation */
static int read_arguments(const char **source,
                          char args[MAX_PARAMS][256],
                          int *arg_count)
{
    char argument[256];
    const char *ptr;
    int arg_length = 0;
    int depth = 0;
    int count = 0;
    int valid = 1;
    char quote;

    ptr = *source;

    while(*ptr != '\0')
    {
        if(*ptr == '"' || *ptr == '\'')
        {
            quote = *ptr;

            if(arg_length < 255)
            {
                argument[arg_length++] = *ptr;
            }
            else
            {
                valid = 0;
            }

            ptr++;

            while(*ptr != '\0')
            {
                if(arg_length < 255)
                {
                    argument[arg_length++] = *ptr;
                }
                else
                {
                    valid = 0;
                }

                if(*ptr == '\\')
                {
                    ptr++;

                    if(*ptr != '\0')
                    {
                        if(arg_length < 255)
                        {
                            argument[arg_length++] = *ptr;
                        }
                        else
                        {
                            valid = 0;
                        }

                        ptr++;
                    }
                }
                else if(*ptr == quote)
                {
                    ptr++;
                    break;
                }
                else
                {
                    ptr++;
                }
            }

            continue;
        }

        if(*ptr == '(')
        {
            depth++;
        }
        else if(*ptr == ')')
        {
            if(depth == 0)
            {
                break;
            }

            depth--;
        }

        if(*ptr == ',' && depth == 0)
        {
            argument[arg_length] = '\0';
            trim_spaces(argument);

            if(count >= MAX_PARAMS)
            {
                valid = 0;
            }
            else
            {
                strcpy(args[count], argument);
            }

            count++;
            arg_length = 0;
            ptr++;

            continue;
        }

        if(arg_length < 255)
        {
            argument[arg_length++] = *ptr;
        }
        else
        {
            valid = 0;
        }

        ptr++;
    }

    if(*ptr != ')')
    {
        *source = ptr;
        *arg_count = count;
        return 0;
    }

    if(arg_length > 0 || count > 0)
    {
        argument[arg_length] = '\0';
        trim_spaces(argument);

        if(count >= MAX_PARAMS)
        {
            valid = 0;
        }
        else
        {
            strcpy(args[count], argument);
        }

        count++;
    }

    ptr++;

    *source = ptr;
    *arg_count = count;

    return valid;
}

/* Expands object-like and function-like macros in a source line */
static char *expand_macros_recursive(const char *line,
                                     struct macro_table *table,
                                     int depth)
{
    char *result;
    char *expanded;
    char word[MAX_NAME];
    char args[MAX_PARAMS][256];
    size_t length = 0;
    size_t capacity = 1024;
    size_t word_length;
    const char *source;
    const char *start;
    const char *next;
    const char *invocation;
    struct macro *ptr;
    int j;
    int arg_count;
    int valid;
    char quote;

    /* Prevent infinite expansion caused by recursive macro definitions */
    if(depth >= MAX_EXPANSION_DEPTH)
    {
        return copy_string(line);
    }

    result = malloc(capacity);

    if(result == NULL)
    {
        return NULL;
    }

    result[0] = '\0';

    source = line;

    while(*source != '\0')
    {
        /* Preserve string and character literals */
        if(*source == '"' || *source == '\'')
        {
            quote = *source;

            if(!append_n(&result, &length, &capacity, source, 1))
            {
                free(result);
                return NULL;
            }

            source++;

            while(*source != '\0')
            {
                if(!append_n(&result, &length, &capacity, source, 1))
                {
                    free(result);
                    return NULL;
                }

                if(*source == '\\')
                {
                    source++;

                    if(*source != '\0')
                    {
                        if(!append_n(&result, &length, &capacity,
                                     source, 1))
                        {
                            free(result);
                            return NULL;
                        }

                        source++;
                    }
                }
                else if(*source == quote)
                {
                    source++;
                    break;
                }
                else
                {
                    source++;
                }
            }
        }
        else if(is_alpha(*source) || *source == '_')
        {
            start = source;
            invocation = source;

            while(is_alnum(*source))
            {
                source++;
            }

            word_length = source - start;

            ptr = NULL;

            if(word_length < MAX_NAME)
            {
                memcpy(word, start, word_length);
                word[word_length] = '\0';

                for(j = 0; j < table->count; j++)
                {
                    if(strcmp(word, table->macros[j].name) == 0)
                    {
                        ptr = &table->macros[j];
                        break;
                    }
                }
            }

            if(ptr == NULL || ptr->is_function == 0)
            {
                if(ptr != NULL)
                {
                    expanded = expand_macros_recursive(ptr->replacement,
                                                       table, depth + 1);

                    if(expanded == NULL)
                    {
                        free(result);
                        return NULL;
                    }

                    if(!append_text(&result, &length, &capacity, expanded))
                    {
                        free(expanded);
                        free(result);
                        return NULL;
                    }

                    free(expanded);
                }
                else
                {
                    if(!append_n(&result, &length, &capacity,
                                 start, word_length))
                    {
                        free(result);
                        return NULL;
                    }
                }
            }
            else
            {
                next = source;

                while(*next == ' ' || *next == '\t')
                {
                    next++;
                }

                if(*next != '(')
                {
                    if(!append_n(&result, &length, &capacity,
                                 start, word_length))
                    {
                        free(result);
                        return NULL;
                    }
                }
                else
                {
                    source = next + 1;

                    arg_count = 0;

                    valid = read_arguments(&source, args, &arg_count);

                    if(valid == 0 || arg_count != ptr->param_count)
                    {
                        if(!append_n(&result, &length, &capacity,
                                     invocation, source - invocation))
                        {
                            free(result);
                            return NULL;
                        }
                    }
                    else
                    {
                        expanded = substitute_parameters(ptr, args);

                        if(expanded == NULL)
                        {
                            free(result);
                            return NULL;
                        }

                        {
                            char *temp;

                            temp = expand_macros_recursive(expanded, table,
                                                           depth + 1);
                            free(expanded);
                            expanded = temp;
                        }

                        if(expanded == NULL)
                        {
                            free(result);
                            return NULL;
                        }

                        if(!append_text(&result, &length, &capacity,
                                        expanded))
                        {
                            free(expanded);
                            free(result);
                            return NULL;
                        }

                        free(expanded);
                    }
                }
            }
        }
        else
        {
            if(!append_n(&result, &length, &capacity, source, 1))
            {
                free(result);
                return NULL;
            }

            source++;
        }
    }

    return result;
}


/* Expands macros in the given source line */
char *expand_macros(const char *line, struct macro_table *table)
{
    return expand_macros_recursive(line, table, 0);
}
