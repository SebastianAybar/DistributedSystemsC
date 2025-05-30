// #include <cstdint>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "roomman.h"
#include "roommanprotocol.h"
#include "roommanrpc.h"
#include "marshalling.h"

int rpc_call_handle_init(uint8_t* payload, uint16_t msg_id, uint8_t* response) {
    // Decode payload
    uint16_t clear_param;
    uint16_t default_capacity = 0;

    //pointer zeigt auf den Anfang des payloads
    uint8_t *decode_ptr = payload;

    // clear param holen
    decode_ptr += rpc_decode_uint16(decode_ptr, &clear_param);
    // default capacity holen
    decode_ptr += rpc_decode_uint16(decode_ptr, &clear_param);

    // Call library function
    roomman_result_t result = roomman_init((bool)clear_param, default_capacity);

    // Build response header
    // uint8_t response[ROOMMAN_RPC_PROT_HEADER_SIZE + 2]; // Header + 2 Bytes für int16_t
    uint8_t* resp_ptr = response;
    
    *resp_ptr++ = ROOMMAN_RPC_PROT_VERSION; // Version
    *resp_ptr++ = (result < 0) ? (ROOMMAN_RPC_MASK_FLAG_RESPONSE | ROOMMAN_RPC_MASK_FLAG_ERROR) : ROOMMAN_RPC_MASK_FLAG_RESPONSE; // Flags
    *resp_ptr++ = (msg_id >> 8) & 0xFF;  // Msg-ID (Big Endian)
    *resp_ptr++ = msg_id & 0xFF;
    *resp_ptr++ = 0x00; // Payload-Length (2 Bytes, hier 0x0002)
    *resp_ptr++ = 0x02;
    *resp_ptr++ = (ROOMMAN_RPC_FUNCID_INIT >> 8) & 0xFF; // RPC-Call-ID
    *resp_ptr++ = ROOMMAN_RPC_FUNCID_INIT & 0xFF;

    // Build payload
    resp_ptr += rpc_encode_int16(resp_ptr, result);

    // Send response (angenommen, client_fd ist global oder übergeben)
    // write(client_fd, response, sizeof(response));

    return sizeof(resp_ptr - response); // Gesamtgröße der Response
}

int rpc_call_handle_create(uint8_t* payload, uint16_t msg_id, uint8_t* response)
{
    printf("1.\n");
    // decode payload (function parameters)
    char building[ROOMMAN_MAX_NAME + 1] = {0};
    char room[ROOMMAN_MAX_NAME + 1] = {0};
    uint16_t capacity;

    printf("2.\n");

    uint8_t* decode_ptr = payload;
    decode_ptr += rpc_decode_sstring(decode_ptr, building, ROOMMAN_MAX_NAME);  // Building-Name
    decode_ptr += rpc_decode_sstring(decode_ptr, room, ROOMMAN_MAX_NAME);     // Room-Name
    decode_ptr += rpc_decode_uint16(decode_ptr, &capacity);

    printf("3.\n");

    // call lib function
    roomman_id_t room_id = roomman_create_room(building, room, capacity);

    printf("4.\n");

    // build Header
    uint8_t* resp_ptr = response;

    *resp_ptr++ = ROOMMAN_RPC_PROT_VERSION;                     // Version
    *resp_ptr++ = (room_id < 0) ? (ROOMMAN_RPC_MASK_FLAG_RESPONSE | 
                                   ROOMMAN_RPC_MASK_FLAG_ERROR) : ROOMMAN_RPC_MASK_FLAG_RESPONSE; // Flags (Response ± Error)
    *resp_ptr++ = (msg_id >> 8) & 0xFF; // Msg-ID (Big-Endian)
    *resp_ptr++ = msg_id & 0xFF;
    *resp_ptr++ = 0x00; // Payload-Length (8 Bytes)
    *resp_ptr++ = 0x08;
    *resp_ptr++ = (ROOMMAN_RPC_FUNCID_CREATE >> 8) & 0xFF; // RPC-Call-ID
    *resp_ptr++ = ROOMMAN_RPC_FUNCID_CREATE & 0xFF;

    printf("5.\n");

    // build Payload
    resp_ptr += rpc_encode_int32(resp_ptr, room_id);                        // Room-ID (4 Bytes)
    resp_ptr += rpc_encode_int16(resp_ptr, (room_id < 0) ? room_id : 0);    // Error-Code (2 Bytes)
    // (Reservierte 2 Bytes für Alignment, falls nötig)
    resp_ptr += 2;  // Padding

    printf("response size: %ld\n", (resp_ptr - response));
    return (resp_ptr - response);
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
