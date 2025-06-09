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
#ifdef DEBUG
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

void handle_client(int client_fd)
{
    //  - receive header
    uint8_t buffer[1024];  // buffer for header and payload

    while(1) {
        printf("buffer deklariert: ");
        for (int i = 0; i <= 50; i++) {
            printf("%d, ", buffer[i]);
        }
        printf("\n");
        printf("\n");
        
        printf("Waiting for new request...\n");    // ← GEÄNDERT: Bessere Debug-Ausgabe
        ssize_t bytes_read = read(client_fd, buffer, ROOMMAN_RPC_PROT_HEADER_SIZE);
        if (bytes_read == 0) {                     // ← NEU: Prüfung auf geschlossene Verbindung
            printf("Client disconnected.\n");
            break;
        }
        if (bytes_read != ROOMMAN_RPC_PROT_HEADER_SIZE) {
            perror("read Header failed");
            break;
        }

        // header is in buffer now
        printf("buffer nach dem header eingelesen wurde: ");
        for (int i = 0; i <= 50; i++) {
            printf("%d, ", buffer[i]);
        }
        printf("\n");
        printf("\n");

        //  - parse header information
        uint8_t version = buffer[0];
        uint8_t flags = buffer[1];
        uint16_t msg_id = (buffer[2] << 8) | buffer[3];  // Big Endian
        uint16_t payload_len = (buffer[4] << 8) | buffer[5];
        uint16_t rpc_call_id = (buffer[6] << 8) | buffer[7];

        printf("version: %d\nflags: %d\nmsg_id: %d\npayload_len: %d\nrpc_call_id: %d\n", version, flags, msg_id, payload_len, rpc_call_id);
        printf("\n");
        printf("\n");

        //  - parse payload (function parameters)
        if (payload_len > 0) {
            bytes_read = read(client_fd, &buffer[ROOMMAN_RPC_PROT_HEADER_SIZE], payload_len);
            if (bytes_read != payload_len) {
                perror("read payload failed");
                break;
            }
        }

        // payload as well in the buffer now
        printf("buffer mit header und payload: ");
        for (int i = 0; i <= 50 +  payload_len; i++) {
            printf("%d, ", buffer[i]);
        }
        printf("\n");
        printf("\n");



        //  - prepare and send response
        uint8_t response[1024];
        int response_size = 0;
        
        printf("Handling RPC Call ID: 0x%04X\n", rpc_call_id);
        switch (rpc_call_id) 
        {
            case ROOMMAN_RPC_FUNCID_INIT:
                printf("Calling INIT handler\n");
                response_size = rpc_call_handle_init(&buffer[ROOMMAN_RPC_PROT_HEADER_SIZE], msg_id, response);
                break;
            case ROOMMAN_RPC_FUNCID_CREATE:
                printf("Calling CREATE handler\n");
                response_size = rpc_call_handle_create(&buffer[ROOMMAN_RPC_PROT_HEADER_SIZE], msg_id, response);
                break;
            case ROOMMAN_RPC_FUNCID_DIRECTORY:
                printf("Calling DIRECTORY handler\n");
                response_size = rpc_call_handle_directory(&buffer[ROOMMAN_RPC_PROT_HEADER_SIZE], msg_id, response);
                break;
            case ROOMMAN_RPC_FUNCID_READENTRY:
                printf("Calling READENTRY handler\n");
                response_size = rpc_call_handle_readentry(&buffer[ROOMMAN_RPC_PROT_HEADER_SIZE], msg_id, response);
                break;
            default:
                printf("Unbekannte RPC-Funktions-ID: %d\n", rpc_call_id);
                break;
        }

        printf("Sending response (%d bytes): ", response_size);
        for (int i = 0; i < response_size; i++) {
            printf("%02X ", response[i]);
        }
        printf("\n");

            if (response_size > 0) {
                ssize_t written = write(client_fd, response, response_size);
            if (written != response_size) {
                perror("write failed");
                break;
            }
        } else {
            printf("No response to send\n");
        }

        // close(client_fd);
        // printf("Client disconnected.\n");
    }
    close(client_fd);
}

int start_server(char *ipaddr, unsigned long port)
{
    // ------------- setup socket ------------
    int server_fd = socket(AF_INET, SOCK_STREAM, 0); //create socket with IPV4 and TCP
    if (server_fd < 0)
    {
        perror("socket failed\n");
        exit(EXIT_FAILURE);
    }

    int opt_value = 1;
    int result_setsocket = setsockopt(server_fd, // socket
                           SOL_SOCKET, //generell Socket Options
                           SO_REUSEADDR, // for reusing the adress directly after it's free again 
                           &opt_value, // option value, 1 for activating reuse of adress
                           sizeof(opt_value)); // just to know how much bytes to read for opt_value
    if (result_setsocket < 0) // setsockopt returns 0 for success and -1 for failure
    {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }



    // ------------- bind socket ---------------
    // bind() braucht eine Adresse eines Sockets
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = inet_addr(ipaddr);


    int result_bind_socket = bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    if (result_bind_socket < 0) 
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    

    // ------------- listen ---------------
    int result_listen = listen(server_fd, 5);
    if (result_listen < 0)
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }


    // -------- loop for new connections --------------
    int client_fd;
    while (1) {
        // accept client request
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        // accept the queued requests from server_fd and writes automtically the client data in client_addr
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_addr_len);
        printf("acceptet request\n");
    
        if (client_fd < 0) {
            perror("accept failed");
            continue;  // try again
        }

        // print Client-IP
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("\n");
        printf("Neuer Client verbunden: %s:%d\n", client_ip, ntohs(client_addr.sin_port));
        printf("\n");
        printf("\n");
     
        // handle client request in a loop (until client terminates):
        handle_client(client_fd);
        //  - receive header
        //  - parse header information
        //  - parse payload (function parameters)
        //  - prepare and send response
        // close(client_fd);
    }
    // close(client_fd);
    // close(server_fd);
    return 0;
}


/**
 * @brief Main program
 */
int main(int argc, char* argv[])
{
    // Default hostname and Port
    unsigned long port = DEFAULT_PORT;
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
