
#include <arpa/inet.h>
#include <string.h>

#include "marshalling.h"

// All functions should return the number of converted bytes

int rpc_encode_octet(uint8_t* buffer, uint8_t data)
{
    return 0;
}

int rpc_encode_int16(uint8_t* buffer, int16_t data)
{
	buffer[0] = (data >> 8) & 0xFF;  // High-Byte
    buffer[1] = data & 0xFF;         // Low-Byte
    return 2;  // Anzahl geschriebener Bytes
}

int rpc_encode_uint16(uint8_t* buffer, uint16_t data)
{
	return 0;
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
    // 1. Stringlänge begrenzen und Nullterminierung sicherstellen
    size_t str_len = strnlen(str, size);
    
    // 2. Stringinhalt kopieren (inkl. Nullbyte)
    memcpy(buffer, str, str_len);
    
    // 3. Rest mit Nullbytes auffüllen (Padding)
    if (str_len < size) {
        memset(buffer + str_len, 0, size - str_len);
    }
    
    return size; // Immer 'size' Bytes geschrieben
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
	*data = (buffer[0] << 8) | buffer[1];
    return 2; // Anzahl der gelesenen Bytes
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
    memcpy(str, buffer, size);  // Kopiere genau 32 Bytes
    str[size] = '\0';           // Nullterminierung
    return size;   
    //// Kopiere den String in den Buffer
    // size_t str_len = strlen(str);
    
    // // Sicherstellen, dass der String nicht zu lang ist
    // if (str_len > size) {
    //     return -1; // Fehler: String zu lang
    // }

    // // String kopieren (inkl. Null-Terminator)
    // memcpy(buffer, str, str_len);
    
    // // Rest mit Null-Bytes auffüllen (Padding)
    // if (str_len < size) {
    //     memset(buffer + str_len, 0, size - str_len);
    // }
    
    // return size; // Anzahl der geschriebenen Bytes (immer 'size')
}
