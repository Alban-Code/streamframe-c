#ifndef CRC_H
#define CRC_H

#include <stdint.h>
#include <stddef.h>

uint32_t crc_function(uint8_t *data, size_t data_length);

#endif