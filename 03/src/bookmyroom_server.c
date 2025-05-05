/**
 * @file
 * @brief	Bookmyroom Server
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
#include <errno.h>

#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


#include "roommanprotocol.h"
#include "roommanrpc.h"
#include "roomman.h"

#define DEFAULT_PORT    (1701U)
#define DEFAULT_HOST    "127.0.0.1"

/**
 * @brief Debug support macros
 *
 * Output messages if @c verbose is higher than a given level.
 *
 * NOTE: Usage @c debug((<printf-params>)); i.e. use @e two brackets
 *       to enclose the printf parameter list!
 */
#ifdef EBUG
#define debug(x) do { printf x ; fflush(stdout);  } while (0)
#else
#define debug(x)
#endif

/**
 * @brief Print usage information
 */
static void rtfm(char* argv[])
{
    printf("Usage: %s {<Option>} <param1> \n", argv[0]);
    printf("Function: Bookmyroom server\n");
    printf("Options:\n");
    printf("     -p {<port>}                    - port to run the server\n");
    printf("     -h {<IP address>}              - IP address to run the server on (default: 127.0.0.1\n");
}

int start_server(char *ipaddr, unsigned long port)
{
    // setup socket
    // ...

    // bind socket
    // ...

    // listen for connections
    // ...

    // loop for new connections
    while (1) {
        // accept client request

        // handle client request in a loop (until client terminates):
        //  - receive header
        //  - parse header information
        //  - parse payload (function parameters)
        //  - prepare and send response

    }

    // close socket
    return 0;
}

/**
 * @brief Main program
 */
int main(int argc, char* argv[])
{
    // Default hostname and Port
    unsigned long  port = DEFAULT_PORT;
    char *ipaddr = DEFAULT_HOST;
    char option;
    char *end;

    // parse arguments
    while ((option = getopt(argc, argv, "?h:p:v")) != -1)
    {
        switch(option)
        {
            case '?':
                rtfm(argv);
                return EXIT_SUCCESS;
                break;
            case 'p':
                port = strtoul(optarg, &end, 0);
                if (end == optarg)
                {
                    rtfm(argv);
                    exit(EXIT_FAILURE);
                }
                break;
            case 'h':
                ipaddr = optarg;
                break;
        }
    }
    if(argc - optind)
    {
        rtfm(argv);
        return 0;
    }

    return start_server(ipaddr, port);
}
