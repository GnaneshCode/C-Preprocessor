
#include <stdio.h>
#include <stdlib.h>
#include "macro_handler.h"

int main()
{
    struct macro_table table = {0};
    char *result;

    add_macro(&table, "#define PI 3.14");
    add_macro(&table, "#define SQUARE(x) ((x) * (x))");

    result = expand_macros("float area = PI;", &table);
    printf("%s\n", result);
    free(result);

    result = expand_macros("int value = SQUARE(5);", &table);
    printf("%s\n", result);
    free(result);

    for(int i = 0; i < table.count; i++)
    {
        free(table.macros[i].replacement);
    }

    return 0;
}
