/*
 * bookmyroom.x - Sun RPC Interface Definition for Room Manager
 */

%#include "roomman.h"

/* Data types */
typedef int roomman_id_t;
typedef short roomman_result_t;

/* Fixed-length string for room and building names */
typedef string roomman_name_t<ROOMMAN_MAX_NAME>;

/* Structure for init parameters */
struct init_args {
    bool clear;
    unsigned short default_capacity;
};

/* Structure for create room parameters */
struct create_room_args {
    roomman_name_t building_name;
    roomman_name_t room_name;
    unsigned short max_pers;
};

/* Structure for update parameters */
struct update_args {
    roomman_id_t rid;
    unsigned short new_capacity;
    unsigned int reserve_duration;
};

/* Structure for room information (used in readentry) */
struct room_info {
    roomman_name_t building;
    roomman_name_t name;
    unsigned short capacity;
    unsigned int reserved_for;
};

/* Structure for lookup parameters */
struct lookup_args {
    roomman_name_t building;
    roomman_name_t room_name;
};

/* Structure for directory parameters */
struct directory_args {
    int fd;
    roomman_name_t building;
    roomman_name_t room_name;
};

/* Structure for directory result */
struct directory_result {
    int fd;
    roomman_id_t room_id;
};

/* RPC Program Definition */
program BOOKMYROOM_PROG {
    version BOOKMYROOM_VERS {
        /* roomman_init(bool clear, uint16_t default_capacity) */
        roomman_result_t ROOMMAN_INIT(init_args) = 1;
        
        /* roomman_create_room(char *building_name, char *room_name, uint16_t max_pers) */
        roomman_id_t ROOMMAN_CREATE_ROOM(create_room_args) = 2;
        
        /* roomman_delete_room(roomman_id_t rid) */
        roomman_result_t ROOMMAN_DELETE_ROOM(roomman_id_t) = 3;
        
        /* roomman_update(roomman_id_t rid, uint16_t new_capacity, uint32_t reserve_duration) */
        roomman_result_t ROOMMAN_UPDATE(update_args) = 4;
        
        /* roomman_readentry(roomman_id_t rid, ...) */
        room_info ROOMMAN_READENTRY(roomman_id_t) = 5;
        
        /* roomman_lookup(const char* building, const char* room_name) */
        roomman_id_t ROOMMAN_LOOKUP(lookup_args) = 6;
        
        /* roomman_directory(int32_t* fdptr, const char* building, const char* room_name) */
        directory_result ROOMMAN_DIRECTORY(directory_args) = 7;
    } = 1;
} = 0x20000001;