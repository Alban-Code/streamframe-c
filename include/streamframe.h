#ifndef STREAMFRAME_H
#define STREAMFRAME_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define MAX_SIZE 256
#define FRAME_SIZE (MAX_SIZE + 9)

typedef enum decoder_state
{
    WAIT_MAGIC,
    READ_HEADER,
    READ_PAYLOAD,
    READ_CRC,
    VALIDATE,
    COMPLETE
} decoder_state_t;

typedef struct decoder
{
    decoder_state_t state;
    size_t bytes_received;
    size_t bytes_left;
    uint8_t payload[MAX_SIZE];
    uint8_t type;
    uint16_t length;
    uint8_t frame[FRAME_SIZE];
} decoder_t;

decoder_t sf_decoder_init();

int sf_decoder_feed(decoder_t *decoder, uint8_t *data, size_t data_length);

bool sf_decoder_is_ready(decoder_t *decoder);

int sf_encode(uint8_t type, uint16_t length, uint8_t *payload, uint8_t *output);

void sf_decoder_reset(decoder_t *dec);

#endif