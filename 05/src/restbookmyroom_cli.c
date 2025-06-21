/**
 * @file    roomman_cli.c
 * @brief   Room management via text-based menu
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <assert.h>

#include "restroomman.h"

/**
 * @brief Debug support macros
 *
 * Output messages if @c verbose is higher than a given level.
 *
 * NOTE: Usage @c debug((<printf-params>)); i.e. use @e two brackets
 *       to enclose the printf parameter list!
 */
#ifdef EBUG
static int verbose = 0;
#define debug(x) do { printf x ; fflush(stdout);  } while (0)
#define debug1(x) do { if(verbose >= 1) { printf x ; fflush(stdout); } } while (0)
#define debug2(x) do { if(verbose >= 2) { printf x ; fflush(stdout); } } while (0)
#define debug3(x) do { if(verbose >= 3) { printf x ; fflush(stdout); } } while (0)
#define debug4(x) do { if(verbose >= 4) { printf x ; fflush(stdout); } } while (0)
#else
#define debug(x)
#define debug1(x)
#define debug2(x)
#define debug3(x)
#define debug4(x)
#endif

static void _rtfm(char* progname)
{
    printf("Usage: %s {<Option>} <param1> \n", progname);
    printf("Function: Room Manager CLI Client\n");
    printf("Optionen:\n");
    printf("     -h {<hostname>}                - hostname of the server\n");
}

static void _cli_commands() {
    printf("\nCommands:\n");
    printf("        q                           - quit\n");
    printf("        n                           - create new room\n");
    printf("        d                           - delete a room\n");
    printf("        l                           - list all rooms\n");
    printf("        t                           - toggle the reservation of a room\n");
    printf("        r                           - prolong the room reservation\n");
    printf("        u                           - update the room capacity\n");
    printf("> ");
    fflush(stdout);
}


static void _flushinput(void)
{
    while(getchar() != '\n')
        ;
}

/*
 * Helper function for reading a name
 */
static void _getname_helper(char *name, size_t size)
{
    fflush(stdout);
    memset(name, 0, size);
    fgets(name, RESTROOMMAN_MAX_NAME, stdin);
    if(name[(size = (strlen(name)-1))] == '\n')
        name[size] = '\0';
}

/*
 * Helper function for reading a number
 */
static void _getnumber_helper(int *num)
{
    fflush(stdout);
    while(scanf("%d", num) != 1)
    {
        printf("Not a valid number, please try again: ");
        _flushinput();
    }
    _flushinput();
}


void restroomman_init(char *hostname) {}
void restroomman_terminate(void) {}

int main(int argc, char*argv[])
{
    /*
     * predefined hostname and port
     */
    char *hostname = "localhost";
    int cmd;
    char building[RESTROOMMAN_MAX_NAME+2];
    char room[RESTROOMMAN_MAX_NAME+2];
    int capacity;
    int duration;

    /*
     * parse command line arguments
     */
    while ((cmd = getopt(argc, argv, "?h:v")) != -1)
    {
        switch(cmd)
        {
            case '?':
                _rtfm(argv[0]);
                return EXIT_SUCCESS;
                break;
            case 'h':
                hostname = optarg;
                break;
#ifdef EBUG
            case 'v':
                ++verbose;
                break;
#endif
        }
    }

    /*
     * connect to server
     */
    restroomman_init(hostname);

    /*
     * Main Command loop
     */
    do {
        _cli_commands();
        cmd = getchar();
        _flushinput();
        switch (cmd) {
            case 'n':
                printf("creating a new room:\n");
                printf("        building: ");
                _getname_helper(building, sizeof(building));

                printf("        room name: ");
                _getname_helper(room, sizeof(room));

                printf("        capacity: ");
                _getnumber_helper(&capacity);

                /**
                 * TODO: implement create room
                 */

                break;
            case 'd':
                printf("deleting room:\n");
                printf("        building: ");
                _getname_helper(building, sizeof(building));

                printf("        room name: ");
                _getname_helper(room, sizeof(room));

                /**
                 * TODO: implement delete room
                 */

                break;
            case 'l':
                printf("listing rooms:\n");
                printf("        building (leave blank for all buildings): ");
                _getname_helper(building, sizeof(building));

                /**
                 * TODO: implement list rooms
                 */

                break;
            case 't':
                printf("toggling room reservation:\n");
                printf("        building: ");
                _getname_helper(building, sizeof(building));

                printf("        room name: ");
                _getname_helper(room, sizeof(room));

                /**
                 * TODO: implement toggle reservation
                 */

                break;
            case 'r':
                printf("prolonging room reservation:\n");
                printf("        building: ");
                _getname_helper(building, sizeof(building));

                printf("        room name: ");
                _getname_helper(room, sizeof(room));

                printf("        duration: ");
                _getnumber_helper(&duration);

                /**
                 * TODO: implement prolong reservation
                 */

                break;
            case 'c':
                printf("updating room capacity:\n");
                printf("        building: ");
                _getname_helper(building, sizeof(building));

                printf("        room name: ");
                _getname_helper(room, sizeof(room));

                printf("        capacity: ");
                _getnumber_helper(&capacity);

                /**
                 * TODO: implement update capacity
                 */

                break;
            case 'q':
                printf("quit\n");
                break;
            default:
                printf("unknown command\n\n");
        }
    }
    while(cmd != EOF && cmd != 'q');

    restroomman_terminate();
}
