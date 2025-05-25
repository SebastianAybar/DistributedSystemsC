#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "roomman.h"
#include "roommanprotocol.h"
#include "roommanrpc.h"
#include "marshalling.h"

int rpc_call_handle_init(uint8_t* payload, uint16_t msg_id)
{
    // decode payload (function parameters)
    uint16_t offset = 0;
    uint16_t clear_param;
    uint16_t default_capacity;
    
    offset += rpc_decode_uint16(payload + offset, &clear_param);
    offset += rpc_decode_uint16(payload + offset, &default_capacity);
    
    // need a bool for roomman_init()
    bool clear = (clear_param != 0);

    // call lib function
    roomman_result_t result = roomman_init(clear, default_capacity);

    // create Response-Payload
    uint8_t response[1024];
    int resp_size = 0;
    
    // Header (8 Bytes)
    resp_size += rpc_encode_octet(&response[resp_size], ROOMMAN_RPC_PROT_VERSION);  // Version
    resp_size += rpc_encode_octet(&response[resp_size], ROOMMAN_RPC_MASK_FLAG_RESPONSE); // Flags
    resp_size += rpc_encode_uint16(&response[resp_size], msg_id);  // Original Msg-ID
    resp_size += rpc_encode_uint16(&response[resp_size], 2);       // Payload-Length (2 Bytes für int16_t)
    resp_size += rpc_encode_uint16(&response[resp_size], ROOMMAN_RPC_FUNCID_INIT); // RPC-ID
    
    // Payload (nur Return-Wert)
    resp_size += rpc_encode_int16(&response[resp_size], result);


    printf("[DEBUG] Response Header: ");
    for (int i = 0; i < 8; i++) { // Erste 8 Bytes = Header
        printf("%02X ", response[i]);
    }
    printf("\n");

    // sending Response back to handle function
    memcpy(payload, response, resp_size);  // overwrite Payload-Buffer
    return resp_size;
}

// int rpc_call_handle_create(uint8_t* payload, uint16_t msg_id)
// {
//     // decode payload (function parameters)

//     // call lib function

//     // return response size
//     return 0;
// }

int rpc_call_handle_create(uint8_t* payload, uint16_t msg_id) {
    // 1. Parameter dekodieren
    uint16_t offset = 0;
    char building[ROOMMAN_MAX_NAME + 1] = {0};
    char room[ROOMMAN_MAX_NAME + 1] = {0};
    uint16_t capacity;

    offset += rpc_decode_sstring(payload + offset, building, ROOMMAN_MAX_NAME);
    offset += rpc_decode_sstring(payload + offset, room, ROOMMAN_MAX_NAME);
    offset += rpc_decode_uint16(payload + offset, &capacity);

    // 2. Library-Funktion aufrufen
    roomman_id_t room_id = roomman_create_room(building, room, capacity);

    // 3. Response erstellen
    uint8_t response[1024];
    int resp_size = 0;

    if (room_id >= 0) { // Erfolg
        resp_size += rpc_encode_octet(response + resp_size, ROOMMAN_RPC_PROT_VERSION);
        resp_size += rpc_encode_octet(response + resp_size, ROOMMAN_RPC_MASK_FLAG_RESPONSE);
        resp_size += rpc_encode_uint16(response + resp_size, msg_id);
        resp_size += rpc_encode_uint16(response + resp_size, sizeof(roomman_id_t));
        resp_size += rpc_encode_uint16(response + resp_size, ROOMMAN_RPC_FUNCID_CREATE);
        resp_size += rpc_encode_int32(response + resp_size, room_id);
    } else { // Fehler
        resp_size += rpc_encode_octet(response + resp_size, ROOMMAN_RPC_PROT_VERSION);
        resp_size += rpc_encode_octet(response + resp_size, ROOMMAN_RPC_MASK_FLAG_RESPONSE | ROOMMAN_RPC_MASK_FLAG_ERROR);
        resp_size += rpc_encode_uint16(response + resp_size, msg_id);
        resp_size += rpc_encode_uint16(response + resp_size, sizeof(int32_t));
        resp_size += rpc_encode_uint16(response + resp_size, ROOMMAN_RPC_FUNCID_CREATE);
        resp_size += rpc_encode_int32(response + resp_size, room_id);
    }

    memcpy(payload, response, resp_size);
    return resp_size;
}

int rpc_call_handle_delete(uint8_t* payload, uint16_t msg_id)
{
    // decode payload (function parameters)

    // call lib function

    // return response size
    return 0;
}

int rpc_call_handle_update(uint8_t* payload, uint16_t msg_id)
{
    // decode payload (function parameters)

    // call lib function

    // return response size
    return 0;
}

int rpc_call_handle_lookup(uint8_t* payload, uint16_t msg_id)
{
    // decode payload (function parameters)

    // call lib function

    // return response size
    return 0;
}

int rpc_call_handle_readentry(uint8_t* payload, uint16_t msg_id)
{
    // decode payload (function parameters)

    // call lib function

    // return response size
    return 0;
}

int rpc_call_handle_directory(uint8_t* payload, uint16_t msg_id)
{
    // decode payload (function parameters)

    // call lib function

    // return response size
    return 0;
}
