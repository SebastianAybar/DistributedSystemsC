
#include <arpa/inet.h>
#include <string.h>

#include "marshalling.h"

// All functions should return the number of converted bytes

int rpc_encode_octet(uint8_t* buffer, uint8_t data)
{
    // nothing much to do
	return 0;
}

int rpc_encode_int16(uint8_t* buffer, int16_t data)
{
	return 0;
}

int rpc_encode_uint16(uint8_t* buffer, uint16_t data)
{
	return 0;
}

int rpc_encode_int32(uint8_t* buffer, int32_t data)
{
	return 0;
}

int rpc_encode_uint32(uint8_t* buffer, uint32_t data)
{
	return 0;
}

int rpc_encode_sstring(uint8_t* buffer, char* str, size_t size)
{
	return 0;
}

int rpc_decode_octet(uint8_t* buffer, uint8_t* data)
{
    // nothing much to do
	return 0;
}

int rpc_decode_int16(uint8_t* buffer, int16_t* data)
{
	return 0;
}

int rpc_decode_uint16(uint8_t* buffer, uint16_t* data)
{
	// Big Endian (Network Byte Order) convert to uint16_t
    *data = (buffer[0] << 8) | buffer[1];
    return 2; // # read Bytes
}

int rpc_decode_int32(uint8_t* buffer, int32_t* data)
{
	return 0;
}

int rpc_decode_uint32(uint8_t* buffer, uint32_t* data)
{
	return 0;
}

int rpc_decode_sstring(uint8_t* buffer, char* str, size_t size)
{
    // we know how big the string is ...
    return 0;
}
