#include "decoder_internal.h"

#include "crc32.h"

int handle_wait_magic(decoder_t *dec, uint8_t byte)
{

    // Vérifier si on cherche 0xAA ou 0x55
    if (dec->bytes_received == 0)
    {
        // On cherche OXAA
        if (byte == 0xAA)
        {
            dec->bytes_left = 1;
            dec->bytes_received = 1;
        }
    }
    else
    {
        // On cherche Ox55
        if (byte == 0x55)
        {
            dec->state = READ_HEADER;
            // Le header est composé de 1 octet pour le type et de 2 octets pour length
            dec->bytes_left = 3;
            dec->bytes_received = 0;
        }
        else if (byte == 0xAA)
        {
            // On fait rien je pense
        }
        else
        {
            // erreur, on attendait autre chose, on drop le byte
            dec->bytes_left = 0;
            dec->bytes_received = 0;
        }
    }

    return 0;
}

int handle_read_header(decoder_t *dec, uint8_t byte)
{
    // Le header fait 3 bytes
    if (dec->bytes_received == 0)
    {
        // Premier byte = type (1 octet)
        dec->frame[0] = byte;
        dec->type = byte;
        dec->bytes_received = 1;
        dec->bytes_left = 2;
    }
    else if (dec->bytes_received == 1)
    {
        // 2eme byte = premier byte de la length (2 octets)
        dec->frame[1] = byte;
        dec->bytes_left = 1;
        dec->bytes_received = 2;
        dec->length = byte << 8;
    }
    else
    {
        // Dernier byte de la length
        dec->frame[2] = byte;
        dec->length |= byte;
        dec->bytes_left = dec->length;
        dec->bytes_received = 0;

        // Si la taille du payload est plus importante que la taille max, on revient à 0.
        if (dec->length > MAX_SIZE)
        {
            *dec = sf_decoder_init();
            return -1;
        }
        else if (dec->length == 0)
        {
            // Si payload vide, on passe direct à la lecture du CRC
            dec->state = READ_CRC;
            dec->bytes_left = 4;
            return 0;
        }

        dec->state = READ_PAYLOAD;
    }

    return 0;
}

int handle_read_payload(decoder_t *dec, uint8_t byte)
{
    dec->frame[3 + dec->bytes_received] = byte;
    dec->payload[dec->bytes_received] = byte;
    dec->bytes_received++;
    dec->bytes_left--;

    if (dec->bytes_received == dec->length)
    {
        dec->state = READ_CRC;
        dec->bytes_received = 0;
        dec->bytes_left = 4;
    }

    return 0;
}

int handle_validate(decoder_t *dec)
{
    uint32_t computed_crc = crc_function(dec->frame, dec->length + 3);
    uint32_t received_crc = 0;

    for (int i = 0; i < 4; i++)
    {
        received_crc = (received_crc << 8) | dec->frame[3 + dec->length + i];
    }

    if (computed_crc == received_crc)
    {
        dec->state = COMPLETE;
        return 1;
    }
    else
    {
        // Erreur de CRC, on ré initialise le decoder
        *dec = sf_decoder_init();
        return -1;
    }
}

int handle_read_crc(decoder_t *dec, uint8_t byte)
{
    dec->frame[3 + dec->length + dec->bytes_received] = byte;
    dec->bytes_left--;
    dec->bytes_received++;

    if (dec->bytes_received == 4)
    {
        dec->state = VALIDATE;
        dec->bytes_left = 0;
        dec->bytes_received = 0;
        return handle_validate(dec);
    }

    return 0;
}
