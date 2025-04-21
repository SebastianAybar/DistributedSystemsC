#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <assert.h>

#include "roomman.h"

/**
 * @brief Print usage information
 */
static void rtfm(char* argv[])
{
	printf("Usage: %s {<Option>} <param1> {<param2>}\n", argv[0]);
	printf("Function: Room management\n");
	printf("Options:\n");
	printf("     -l {<building>}                     - show current list of roomnos\n");
	printf("     -n <building> <roomno> [<capacity>] - add new room\n");
	printf("     -c <building> <roomno> <capacity>   - update the capacity of the room\n");
	printf("     -t <building> <roomno>              - toggle room reservation\n");
	printf("     -r <building> <roomno> <duration>   - prolong room reservation\n");
	printf("     -d <building> <roomno>              - delete a room\n");

    exit(EXIT_FAILURE);
}


/**
 * @brief Main program
 */
int main(int argc, char* argv[])
{

    rtfm(argv);

    return 0;
}

