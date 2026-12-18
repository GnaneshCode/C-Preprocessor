
#include "test_header.h"

#define PI 3.14
#define SQUARE(x) ((x) * (x))
#define ADD(a,b) ((a) + (b))
#define MULTIPLY(a,b) ((a) * (b))

// Single-line comment

int main()
{
    /*
       Multi-line comment
       Testing comment removal
    */

    int a = 10;
    int b = 20;

    // Object-like macro
    float pi_value = PI;

    // Function-like macros
    int square = SQUARE(5);
    int sum = ADD(10, 20);
    int product = MULTIPLY(4, 5);

    // Nested parentheses in macro arguments
    int nested = ADD((a + b), (5 * 2));

    // Multiple macro parameters
    int result = ADD(SQUARE(2), 3);

    // String and character literal protection
    char *str1 = "This is // not a comment";
    char *str2 = "This is /* not a comment */";
    char ch = '/';

    // Empty and ordinary lines
    int value = HEADER_VALUE;

    printf("Testing preprocessor\n");

    return 0;
}
