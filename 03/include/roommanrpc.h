/**
 * Copyright (C) 2025 by Oliver Hahm <oliver.hahm@fb2.fra-uas.de>
 *
 * This software is distributed in the hope that it will be useful,
 * or at least interesting, but WITHOUT ANY WARRANTY; without even
 * the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 * PURPOSE. See the GNU Lesser General Public License for more details.
 */

#ifndef __ROOMMANRPC_H__
#define __ROOMMANRPC_H__

// #include <cstdint>
// #include <cstdint>
// #include <cstdint>
#include <stdint.h>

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

/** @brief RPC handler functions
 * @{
 *
 * @param[in] payload           The payload of the received request
 * @param[in] msgid             The MSG ID of the received request
 */

/** Handler for RPC call of roomman_init() */
int rpc_call_handle_init(uint8_t* payload, uint16_t msg_id, uint8_t* response);

/** Handler for RPC call of roomman_create_room() */
int rpc_call_handle_create(uint8_t* payload, uint16_t msg_id, uint8_t* response);

/** Handler for RPC call of roomman_delete_room() */
int rpc_call_handle_delete(uint8_t* payload, uint16_t msg_id);

/** Handler for RPC call of roomman_update() */
int rpc_call_handle_update(uint8_t* payload, uint16_t msg_id);

/** Handler for RPC call of roomman_lookup() */
int rpc_call_handle_lookup(uint8_t* payload, uint16_t msg_id);

/** Handler for RPC call of roomman_readentry() */
int rpc_call_handle_readentry(uint8_t* payload, uint16_t msg_id, uint8_t* response);

/** Handler for RPC call of roomman_directory() */
int rpc_call_handle_directory(uint8_t* payload, uint16_t msg_id, uint8_t* response);

/** @} */

#endif /* __ROOMMANRPC_H__*/
