#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

int callbyvalue(int a, int b)
{
    return 0;
}

void callbyreference(int *a, int *b, int *out)
{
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

    return EXIT_SUCCESS;
}
