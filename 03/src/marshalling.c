
#include <arpa/inet.h>
#include <string.h>

#include "marshalling.h"

// All functions should return the number of converted bytes

int rpc_encode_octet(uint8_t* buffer, uint8_t data)
{
    // nothing much to do
	if (!buffer) return 0;
    
    buffer[0] = data;
    return 1; // 1 Byte geschrieben
}

int rpc_encode_int16(uint8_t* buffer, int16_t data)
{
	if (!buffer) return 0;
    
    buffer[0] = (data >> 8) & 0xFF;  // MSB
    buffer[1] = data & 0xFF;         // LSB
    return 2;
}

int rpc_encode_uint16(uint8_t* buffer, uint16_t data)
{
	if (!buffer) return 0;
    
    buffer[0] = (data >> 8) & 0xFF;  // MSB (Big Endian)
    buffer[1] = data & 0xFF;         // LSB
    return 2; // 2 Bytes geschrieben
}

int rpc_encode_int32(uint8_t* buffer, int32_t data)
{
	buffer[0] = (data >> 24) & 0xFF;
    buffer[1] = (data >> 16) & 0xFF;
    buffer[2] = (data >> 8) & 0xFF;
    buffer[3] = data & 0xFF;
    return 4;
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
    memcpy(str, buffer, size);
    str[size] = '\0'; // Null-Terminierung
    return size;
}
