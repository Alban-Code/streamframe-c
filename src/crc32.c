#include "crc32.h"

/*
 Généré par IA pour plus de simplicité
 */
uint32_t crc_function(uint8_t *data, size_t data_length)
{
    uint32_t crc = 0xFFFFFFFF;

    for (size_t i = 0; i < data_length; i++)
    {
        crc ^= data[i];
        for (int j = 0; j < 8; j++)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320;
            else
                crc = crc >> 1;
        }
    }

    return crc ^ 0xFFFFFFFF;
}