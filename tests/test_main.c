#include "streamframe.h"
#include <stdio.h>

int main(void)
{
    // Données test
    uint8_t payload[] = {0x12, 0x56, 0xA1, 0xBB};
    uint16_t length = 4;
    uint8_t type = 0x03;

    // Encoder
    uint8_t frame[FRAME_SIZE];
    int frame_size = sf_encode(type, length, payload, frame);

    // Decoder
    decoder_t dec = sf_decoder_init();
    sf_decoder_feed(&dec, frame, frame_size);

    if (sf_decoder_is_ready(&dec))
    {
        printf("Voici le type attendu: %d et celui décodé: %d\n", type, dec.type);
        printf("Voici la longueur attendu: %d et celle décodée: %d\n", length, dec.length);
        printf("Payload attendu: ");
        for (int i = 0; i < length; i++)
        {
            printf("%02X ", payload[i]);
        }
        printf("\nPayload décodé: ");
        for (int i = 0; i < dec.length; i++)
        {
            printf("%02X ", dec.payload[i]);
        }
        printf("\n");
    }
    else
    {
        printf("Problème Daniel !\n");
    }

    return 0;
}