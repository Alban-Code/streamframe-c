#ifndef DECODER_INTERNAL_H
#define DECODER_INTERNAL_H

#include "streamframe.h"

void handle_wait_magic(decoder_t *dec, uint8_t byte);
void handle_read_header(decoder_t *dec, uint8_t byte);
void handle_read_payload(decoder_t *dec, uint8_t byte);
void handle_read_crc(decoder_t *dec, uint8_t byte);
int handle_validate(decoder_t *dec);

#endif