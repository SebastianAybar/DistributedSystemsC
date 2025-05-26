/**
 * @file    roomman_cli.c
 * @brief   Room management via text-based menu
 *
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <assert.h>

#include "roomman.h"

#define BOOKMYROOM_DEFAULT_DURATION (90U)

#define BOOKMYROOM_DEFAULT_CAPACITY (10U)

/**
 * If this program is compiled with -DUMMY_IPC and linked against
 * libroomman.a, then it can be used as a stand-alone, non-RPC program.
 * In this case, we have no use for the two functions roomman_rpc_init()
 * and roomman_rpc_terminate(), so we declare them as empty dummies here.
 * Otherwise, if linked against roomman_client.c, it makes uses of
 * sunRPC to talk to a server. In that latter case, roomman_client.c must
 * provide the two functions, so we declare them as external prototypes.
 */
#ifdef UMMY_RPC

void roommanager_rpc_init(char *hostname) {}
void roommanager_rpc_terminate(void) {}

#else

extern void roommanager_rpc_init(char *hostname);
extern void roommanager_rpc_terminate(void);

#include "bookmyroom.h"
#endif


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

static void rtfm(char* progname)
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
    printf("        c                           - update the room capacity\n");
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
    fgets(name, ROOMMAN_MAX_NAME, stdin);
    if(name[(size = (strlen(name)-1))] == '\n')
    {
        name[size] = '\0';
    }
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


/*
 * Error checking
 */
int _check_error(int32_t rc, const char *funcname)
{
    if(rc < 0)
    {
        switch(rc)
        {
            case ROOMMAN_ERR_INVALID_ROOM:
                fprintf(stderr, "\nIn function %s: Error: the room could not be found\n", funcname);
                break;
            case ROOMMAN_ERR_DUPLICATE:
                fprintf(stderr, "\nIn function %s: Error: a room with this name in that building already exists\n", funcname);
                break;
            case ROOMMAN_ERR_NAMETOOLONG:
                fprintf(stderr, "\nIn function %s: Error: the specified name is too long\n", funcname);
                break;
            default:
                fprintf(stderr, "\nIn function %s: Fatal Error\n", funcname);
                exit(EXIT_FAILURE);
        }
        return 1;
    }
    return 0;
}

static void _list(char *building_name)
{
    int status = -1;
    roomman_id_t rid;
    roomman_result_t ret = ROOMMAN_ERR_INVALID_ROOM;
    int any = 0;
    char building[ROOMMAN_MAX_NAME+1];
    char name[ROOMMAN_MAX_NAME+1];
    uint16_t capacity;
    uint32_t duration;

    while ((rid = roomman_directory(&status, building_name, NULL)) >= 0)
    {
        if(!any)
        {
            printf("%-31s %-31s Capacity Reservation\n", "Building", "Name");
            any = 1;
        }
        ret = roomman_readentry(rid, &building[0], &name[0], &capacity, &duration);
        if(!_check_error(ret, "roomman_readentry()"))
        {
            printf("%-31s %-31s %8d %8d\n", building, name, capacity, duration);
        }

    }
    if (rid == ROOMMAN_ERR_INVALID_ROOM)
    {
        if(!any)
            printf("No rooms matching criteria found\n");
    }
}

static void _toggle(const char *building, const char *room)
{
    roomman_id_t rid = roomman_lookup(building, room);
    uint32_t duration;
    roomman_result_t result = roomman_readentry(rid, NULL, NULL, NULL, &duration);
    if (_check_error(result, "roomman_readentry") == 0)
    {
        if (duration == 0U)
        {
            result = roomman_update(rid, 0U, BOOKMYROOM_DEFAULT_DURATION);
            if(!_check_error(result, "roomman_update()"))
            {
                printf("Made reservation for room %s in building %s for the default duration of %d minutes.\n", room, building, BOOKMYROOM_DEFAULT_DURATION);
            }
        }
        else
        {
            result = roomman_update(rid, 0U, 0U);
            if(!_check_error(result, "roomman_update()"))
            {
                printf("Cleared reservation for room %s in building %s.\n", room, building);
            }
        }
    }
}

static void _command_new(void)
{
    char building[ROOMMAN_MAX_NAME+2];
    char room[ROOMMAN_MAX_NAME+2];
    int capacity;

    printf("creating a new room:\n");
    printf("        building: ");
    _getname_helper(building, sizeof(building));

    printf("        room name: ");
    _getname_helper(room, sizeof(room));

    printf("        capacity: ");
    _getnumber_helper(&capacity);

    roomman_id_t rid = roomman_create_room(building, room, capacity);

    if(!_check_error(rid, "roomman_create_room()"))
    {
        printf("Room %s in building %s with capacity %d created.\n", room, building, capacity);
    }
}

static void _command_delete(void)
{
    char building[ROOMMAN_MAX_NAME+2];
    char room[ROOMMAN_MAX_NAME+2];

    printf("deleting room:\n");
    printf("        building: ");
    _getname_helper(building, sizeof(building));

    printf("        room name: ");
    _getname_helper(room, sizeof(room));

    roomman_id_t rid = roomman_lookup(building, room);
    if(!_check_error(rid, "roomman_lookup()"))
    {
        roomman_result_t ret = roomman_delete_room(rid);
        if(!_check_error(ret, "roomman_delete()"))
        {
            printf("Room %s in building %s deleted.\n", room, building);
        }
    }
}

static void _command_list(void)
{
    char building[ROOMMAN_MAX_NAME+2];

    printf("listing rooms:\n");
    printf("        building (leave blank for all buildings): ");
    _getname_helper(building, sizeof(building));

    if (strlen(building) == 0)
    {
        _list(NULL);
    }
    else
    {
        _list(building);
    }
}

static void _command_toggle(void)
{
    char building[ROOMMAN_MAX_NAME+2];
    char room[ROOMMAN_MAX_NAME+2];

    printf("toggling room reservation:\n");
    printf("        building: ");
    _getname_helper(building, sizeof(building));

    printf("        room name: ");
    _getname_helper(room, sizeof(room));

    _toggle(building, room);
}

static void _command_prolong(void)
{
    char building[ROOMMAN_MAX_NAME+2];
    char room[ROOMMAN_MAX_NAME+2];
    int prolongation;

    printf("prolonging room reservation:\n");
    printf("        building: ");
    _getname_helper(building, sizeof(building));

    printf("        room name: ");
    _getname_helper(room, sizeof(room));

    printf("        prolong by: ");
    _getnumber_helper(&prolongation);

    roomman_id_t rid = roomman_lookup(building, room);
    if(!_check_error(rid, "roomman_lookup()"))
    {
        uint32_t duration;
        roomman_result_t result = roomman_readentry(rid, NULL, NULL, NULL, &duration);
        if (_check_error(result, "roomman_readentry") == 0)
        {
            result = roomman_update(rid, 0U, duration + prolongation);
            if(!_check_error(result, "roomman_update()"))
            {
                printf("Prolonged reservation for room %s in building %s to %u minutes.\n", room, building, duration + prolongation);
            }

        }
    }
}


static void _command_update_capacity(void)
{
    char building[ROOMMAN_MAX_NAME+2];
    char room[ROOMMAN_MAX_NAME+2];
    int capacity;

    printf("updating room capacity:\n");
    printf("        building: ");
    _getname_helper(building, sizeof(building));

    printf("        room name: ");
    _getname_helper(room, sizeof(room));

    printf("        capacity: ");
    _getnumber_helper(&capacity);

    roomman_id_t rid = roomman_lookup(building, room);
    if(!_check_error(rid, "roomman_lookup()"))
    {
        uint32_t duration;
        roomman_result_t result = roomman_readentry(rid, NULL, NULL, NULL, &duration);
        if(!_check_error(result, "roomman_readentry()"))
        {
            result = roomman_update(rid, capacity, duration);
            if(!_check_error(result, "roomman_update()"))
            {
                printf("Updated room capacity for room %s in building %s to %d\n", room, building, capacity);
            }
        }
    }
}

static void _command_loop(void)
{
    char cmd;
    do {
        _cli_commands();
        cmd = getchar();
        _flushinput();
        switch (cmd) {
            case 'n':
                _command_new();
                break;
            case 'd':
                _command_delete();
                break;
            case 'l':
                _command_list();
                break;
            case 't':
                _command_toggle();
                break;
            case 'r':
                _command_prolong();
                break;
            case 'c':
                _command_update_capacity();
                break;
            case 'q':
                printf("quit\n");
                break;
            default:
                printf("unknown command\n\n");
        }
    }
    while(cmd != EOF && cmd != 'q');
}

int main(int argc, char*argv[])
{
    /*
     * predefined hostname and port
     */
    char *hostname = "localhost";

    int cmd;

    /*
     * parse command line arguments
     */
    while ((cmd = getopt(argc, argv, "?h:v")) != -1)
    {
        switch(cmd)
        {
            case '?':
                rtfm(argv[0]);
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
     *
     * Invoke rpcgen-generated code here
     */
    roommanager_rpc_init(hostname);

    /*
     * initialize roomman lib
     */
    roomman_init(false, BOOKMYROOM_DEFAULT_CAPACITY);

    /*
     * Main Command loop
     */
    _command_loop();

    roommanager_rpc_terminate();
}
