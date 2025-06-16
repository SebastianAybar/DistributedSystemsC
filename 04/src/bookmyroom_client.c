/*
 * bookmyroom_client.c - RPC Client Wrapper Functions
 * 
 * This file provides RPC wrapper functions that match the roomman API.
 * These functions are called by bookmyroom_cli.c to communicate with the server.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "bookmyroom.h"

static CLIENT *clnt = NULL;

/*
 * Initialize RPC connection to the server
 */
void roommanager_rpc_init(char *hostname) {
    clnt = clnt_create(hostname, BOOKMYROOM_PROG, BOOKMYROOM_VERS, "tcp");
    if (clnt == NULL) {
        clnt_pcreateerror(hostname);
        exit(1);
    }
}

/*
 * Terminate RPC connection
 */
void roommanager_rpc_terminate(void) {
    if (clnt != NULL) {
        clnt_destroy(clnt);
        clnt = NULL;
    }
}

/*
 * RPC wrapper for roomman_init
 */
roomman_result_t roomman_init(bool clear, uint16_t default_capacity) {
    init_args args;
    roomman_result_t *result;
    
    args.clear = clear;
    args.default_capacity = default_capacity;
    
    result = roomman_init_1(&args, clnt);
    if (result == NULL) {
        clnt_perror(clnt, "call failed");
        return ROOMMAN_ERR_FATAL;
    }
    return *result;
}

/*
 * RPC wrapper for roomman_create_room
 */
roomman_id_t roomman_create_room(char *building, char *room, uint16_t capacity) {
    create_room_args args;
    roomman_id_t *result;
    
    args.building_name = building;
    args.room_name = room;
    args.max_pers = capacity;
    
    result = roomman_create_room_1(&args, clnt);
    if (result == NULL) {
        clnt_perror(clnt, "call failed");
        return ROOMMAN_ERR_FATAL;
    }
    return *result;
}

/*
 * RPC wrapper for roomman_delete_room
 */
roomman_result_t roomman_delete_room(roomman_id_t rid) {
    roomman_result_t *result;
    
    result = roomman_delete_room_1(&rid, clnt);
    if (result == NULL) {
        clnt_perror(clnt, "call failed");
        return ROOMMAN_ERR_FATAL;
    }
    return *result;
}

/*
 * RPC wrapper for roomman_update
 */
roomman_result_t roomman_update(roomman_id_t rid, uint16_t new_capacity, uint32_t reserve_duration) {
    update_args args;
    roomman_result_t *result;
    
    args.rid = rid;
    args.new_capacity = new_capacity;
    args.reserve_duration = reserve_duration;
    
    result = roomman_update_1(&args, clnt);
    if (result == NULL) {
        clnt_perror(clnt, "call failed");
        return ROOMMAN_ERR_FATAL;
    }
    return *result;
}

/*
 * RPC wrapper for roomman_readentry
 */
roomman_result_t roomman_readentry(roomman_id_t rid, char *building, char *name, 
                                  uint16_t *capacity, uint32_t *reserved_for) {
    room_info *result;
    
    result = roomman_readentry_1(&rid, clnt);
    if (result == NULL) {
        clnt_perror(clnt, "call failed");
        return ROOMMAN_ERR_FATAL;
    }
    
    // Check if the result indicates an error (empty strings)
    if (strlen(result->building) == 0 && strlen(result->name) == 0 && 
        result->capacity == 0 && result->reserved_for == 0) {
        return ROOMMAN_ERR_INVALID_ROOM;
    }
    
    // Copy the results if pointers are provided
    if (building != NULL) {
        strncpy(building, result->building, ROOMMAN_MAX_NAME);
        building[ROOMMAN_MAX_NAME] = '\0';
    }
    if (name != NULL) {
        strncpy(name, result->name, ROOMMAN_MAX_NAME);
        name[ROOMMAN_MAX_NAME] = '\0';
    }
    if (capacity != NULL) {
        *capacity = result->capacity;
    }
    if (reserved_for != NULL) {
        *reserved_for = result->reserved_for;
    }
    
    return ROOMMAN_SUCCESS;
}

/*
 * RPC wrapper for roomman_lookup
 */
roomman_id_t roomman_lookup(const char *building, const char *room) {
    lookup_args args;
    roomman_id_t *result;
    
    args.building = (char *)building;
    args.room_name = (char *)room;
    
    result = roomman_lookup_1(&args, clnt);
    if (result == NULL) {
        clnt_perror(clnt, "call failed");
        return ROOMMAN_ERR_FATAL;
    }
    return *result;
}

/*
 * RPC wrapper for roomman_directory
 */
roomman_id_t roomman_directory(int32_t *fdptr, const char *building, const char *room_name) {
    directory_args args;
    directory_result *result;
    
    args.fd = (fdptr != NULL) ? *fdptr : -1;
    args.building = (building != NULL) ? (char *)building : "";
    args.room_name = (room_name != NULL) ? (char *)room_name : "";
    
    result = roomman_directory_1(&args, clnt);
    if (result == NULL) {
        clnt_perror(clnt, "call failed");
        return ROOMMAN_ERR_FATAL;
    }
    
    // Update the fd pointer if provided
    if (fdptr != NULL) {
        *fdptr = result->fd;
    }
    
    return result->room_id;
}