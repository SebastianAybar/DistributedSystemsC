/**
 * Copyright (C) 2025 by Oliver Hahm <oliver.hahm@fb2.fra-uas.de>
 *
 * This software is distributed in the hope that it will be useful,
 * or at least interesting, but WITHOUT ANY WARRANTY; without even
 * the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 * PURPOSE. See the GNU Lesser General Public License for more details.
 */

#ifndef MARSHALLING_H
#define MARSHALLING_H

#include <stdint.h>
#include <stdlib.h>

/**
 * helper functions to encode primitive data types
 * @{
 */
int rpc_encode_octet(uint8_t* buffer, uint8_t data);
int rpc_encode_int16(uint8_t* buffer, int16_t data);
int rpc_encode_uint16(uint8_t* buffer, uint16_t data);
int rpc_encode_int32(uint8_t* buffer, int32_t data);
int rpc_encode_uint32(uint8_t* buffer, uint32_t data);
int rpc_encode_sstring(uint8_t* buffer, char* str, size_t size);
/** @} */

/**
 * helper functions to decode primitive data types
 * @{
 */
int rpc_decode_octet(uint8_t* buffer, uint8_t* data);
int rpc_decode_int16(uint8_t* buffer, int16_t* data);
int rpc_decode_uint16(uint8_t* buffer, uint16_t* data);
int rpc_decode_int32(uint8_t* buffer, int32_t* data);
int rpc_decode_uint32(uint8_t* buffer, uint32_t* data);
int rpc_decode_sstring(uint8_t* buffer, char* str, size_t size);
/** @} */

#endif /* MARSHALLING_H */
