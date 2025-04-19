#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

int callbyvalue(int a, int b)
{
    return a + b;
}

void callbyreference(int *a, int *b, int *out)
{
    *out = *a + *b;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage:  %s <Integer 1> <Integer 2>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    /* Call callbyvalue() and callbyreference() with the given integers *
     * print the result to the console */

    char *endpointer1;
    char *endpointer2;
    int a = strtol(argv[1], &endpointer1, 10);
    int b = strtol(argv[2], &endpointer2, 10);

    //Prüfung ob die Eingabe Integer waren
    if (*endpointer1 != '\0' || *endpointer2 != '\0') {
        fprintf(stderr, "Fehler: Bitte gültige ganze Zahlen eingeben.\n");
        return EXIT_FAILURE;
    }

    int result = 0;

    printf("Sum with call by value = %d\n", callbyvalue(a, b));
    callbyreference(&a, &b, &result);
    printf("Sum with call by reference = %d\n", result);

    return EXIT_SUCCESS;
}
