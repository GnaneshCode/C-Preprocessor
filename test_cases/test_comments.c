
#include <stdio.h>
#include <stdlib.h>
#include "comment_removal.h"

int main()
{
    char source[] =
        "int a = 10; // single line comment\n"
        "/* multi-line comment */\n"
        "int b = 20;\n"
        "printf(\"Hello // world\");\n";

    char *result;

    result = remove_comments(source);

    if(result == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    printf("Original code:\n%s\n", source);

    printf("Processed code:\n%s\n", result);

    free(result);

    return 0;
}
