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
    // // decode payload (function parameters)
    // uint16_t offset = 0;
    // uint16_t clear_param;
    // uint16_t default_capacity;
    
    // offset += rpc_decode_uint16(payload + offset, &clear_param);
    // offset += rpc_decode_uint16(payload + offset, &default_capacity);
    
    // bool clear = (clear_param != 0);

    // // call lib function
    // roomman_result_t result = roomman_init(clear, default_capacity);
    
    // // return response size
    return 0;
}

int rpc_call_handle_create(uint8_t* payload, uint16_t msg_id)
{
    // decode payload (function parameters)

    // call lib function

    // return response size
    return 0;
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
