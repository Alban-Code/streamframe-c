#include "decoder_internal.h"
#include "crc32.h"

#include <string.h>

decoder_t sf_decoder_init()
{
    decoder_t decoder = {0};
    decoder.state = WAIT_MAGIC;

    return decoder;
}

int sf_decoder_feed(decoder_t *decoder, uint8_t *data, size_t data_length)
{
    int return_int = 0;
    for (size_t i = 0; i < data_length; i++)
    {
        uint8_t byte = data[i];

        switch (decoder->state)
        {
        case WAIT_MAGIC:
            return_int = handle_wait_magic(decoder, byte);
            break;
        case READ_HEADER:
            return_int = handle_read_header(decoder, byte);
            break;
        case READ_PAYLOAD:
            return_int = handle_read_payload(decoder, byte);
            break;
        case READ_CRC:
            return_int = handle_read_crc(decoder, byte);
            break;
        default:
            break;
        }

        if (return_int != 0)
        {
            return return_int;
        }
    }

    return return_int;
}

bool sf_decoder_is_ready(decoder_t *decoder)
{
    return decoder->state == COMPLETE;
}

static void split_uint16(uint16_t value, uint8_t *high, uint8_t *low)
{
    *low = (uint8_t)(value & 0x00FF);
    *high = (uint8_t)((value >> 8) & 0xFF);
}

static void split_uint32(uint32_t value, uint8_t *b3, uint8_t *b2, uint8_t *b1, uint8_t *b0)
{
    *b0 = (uint8_t)(value & 0xFF);
    *b1 = (uint8_t)((value >> 8) & 0xFF);
    *b2 = (uint8_t)((value >> 16) & 0xFF);
    *b3 = (uint8_t)((value >> 24) & 0xFF);
}

int sf_encode(uint8_t type, uint16_t length, uint8_t *payload, uint8_t *output)
{
    // MAGIC
    output[0] = 0xAA;
    output[1] = 0x55;

    // TYPE
    output[2] = type;

    // LENGTH
    split_uint16(length, &output[3], &output[4]);

    // PAYLOAD
    memcpy(&output[5], payload, length);

    // CRC
    split_uint32(crc_function(&output[2], length + 3), &output[5 + length], &output[5 + length + 1], &output[5 + length + 2], &output[5 + length + 3]);

    return length + 9;
}

void sf_decoder_reset(decoder_t *dec)
{
    *dec = sf_decoder_init();
}