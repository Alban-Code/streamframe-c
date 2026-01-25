#include "streamframe.h"
#include <stdio.h>
#include <string.h>

// Compteurs de tests
static int tests_passed = 0;
static int tests_failed = 0;

// Helper pour afficher résultat
static void test_result(const char *name, int passed)
{
    if (passed)
    {
        printf("  ✓ %s\n", name);
        tests_passed++;
    }
    else
    {
        printf("  ✗ %s\n", name);
        tests_failed++;
    }
}

// =============================================================================
// TEST 1: Encode/Decode basique (ton test existant)
// =============================================================================
void test_basic_encode_decode(void)
{
    printf("\n[Test] Encode/Decode basique\n");

    uint8_t payload[] = {0x12, 0x56, 0xA1, 0xBB};
    uint8_t frame[FRAME_SIZE];
    int frame_size = sf_encode(0x03, 4, payload, frame);

    decoder_t dec = sf_decoder_init();
    int result = sf_decoder_feed(&dec, frame, frame_size);

    test_result("Retourne 1 (succès)", result == 1);
    test_result("Decoder is_ready", sf_decoder_is_ready(&dec));
    test_result("Type correct", dec.type == 0x03);
    test_result("Length correct", dec.length == 4);
    test_result("Payload correct", memcmp(dec.payload, payload, 4) == 0);
}

// =============================================================================
// TEST 2: Trame avec CRC corrompu
// =============================================================================
void test_corrupted_crc(void)
{
    printf("\n[Test] CRC corrompu\n");

    uint8_t payload[] = {0xAA, 0xBB};
    uint8_t frame[FRAME_SIZE];
    int frame_size = sf_encode(0x01, 2, payload, frame);

    // Corrompre le dernier octet (CRC)
    frame[frame_size - 1] ^= 0xFF;

    decoder_t dec = sf_decoder_init();
    int result = sf_decoder_feed(&dec, frame, frame_size);

    test_result("Retourne -1 (erreur)", result == -1);
    test_result("Decoder NOT ready", !sf_decoder_is_ready(&dec));
    test_result("State reset to WAIT_MAGIC", dec.state == WAIT_MAGIC);
}

// =============================================================================
// TEST 3: Length trop grand (> MAX_SIZE)
// =============================================================================
void test_length_overflow(void)
{
    printf("\n[Test] Length > MAX_SIZE\n");

    // Construire manuellement une trame avec length = 1000
    uint8_t bad_frame[] = {
        0xAA, 0x55, // Magic
        0x01,       // Type
        0x03, 0xE8, // Length = 1000 (big endian)
        0x00        // Un octet de payload (on n'en envoie pas plus)
    };

    decoder_t dec = sf_decoder_init();
    int result = sf_decoder_feed(&dec, bad_frame, sizeof(bad_frame));

    test_result("Retourne -1 (erreur)", result == -1);
    test_result("Decoder NOT ready", !sf_decoder_is_ready(&dec));
    test_result("State reset to WAIT_MAGIC", dec.state == WAIT_MAGIC);
}

// =============================================================================
// TEST 4: Payload vide (length = 0)
// =============================================================================
void test_empty_payload(void)
{
    printf("\n[Test] Payload vide\n");

    uint8_t frame[FRAME_SIZE];
    int frame_size = sf_encode(0x05, 0, NULL, frame);

    decoder_t dec = sf_decoder_init();
    int result = sf_decoder_feed(&dec, frame, frame_size);

    test_result("Retourne 1 (succès)", result == 1);
    test_result("Decoder is_ready", sf_decoder_is_ready(&dec));
    test_result("Length = 0", dec.length == 0);
}

// =============================================================================
// TEST 5: Octets parasites avant le magic
// =============================================================================
void test_garbage_before_magic(void)
{
    printf("\n[Test] Garbage avant magic\n");

    uint8_t payload[] = {0x42};
    uint8_t frame[FRAME_SIZE];
    int frame_size = sf_encode(0x02, 1, payload, frame);

    // Ajouter du garbage devant
    uint8_t garbage_and_frame[50];
    garbage_and_frame[0] = 0x00;
    garbage_and_frame[1] = 0xFF;
    garbage_and_frame[2] = 0x12;
    garbage_and_frame[3] = 0x34;
    memcpy(&garbage_and_frame[4], frame, frame_size);

    decoder_t dec = sf_decoder_init();
    int result = sf_decoder_feed(&dec, garbage_and_frame, frame_size + 4);

    test_result("Retourne 1 (succès)", result == 1);
    test_result("Decoder is_ready", sf_decoder_is_ready(&dec));
    test_result("Payload correct", dec.payload[0] == 0x42);
}

// =============================================================================
// TEST 6: Reset après trame incomplète
// =============================================================================
void test_reset_after_incomplete(void)
{
    printf("\n[Test] Reset après trame incomplète\n");

    // TODO(human): Implémenter ce test
    // Étapes:
    // 1. Créer un decoder
    decoder_t dec = sf_decoder_init();
    // 2. Envoyer une trame INCOMPLÈTE (juste le début: magic + header + quelques octets)
    uint8_t incomplete_frame[] = {
        0xAA,
        0x55,
        0xA1,
        0x00,
        0xC7,
        0x77,
        0x74};

    sf_decoder_feed(&dec, incomplete_frame, sizeof(incomplete_frame));
    // 3. Vérifier que le decoder n'est PAS ready
    test_result("Decoder is not ready", !sf_decoder_is_ready(&dec));
    // 4. Appeler sf_decoder_reset()
    sf_decoder_reset(&dec);
    // 5. Envoyer une trame COMPLÈTE valide
    uint8_t payload[] = {0x12, 0x56, 0xA1, 0xBB};
    uint8_t frame[FRAME_SIZE];
    int frame_size = sf_encode(0x03, 4, payload, frame);
    sf_decoder_feed(&dec, frame, frame_size);
    // 6. Vérifier que le decoder IS ready et que les données sont correctes
    test_result("Decoder is ready", sf_decoder_is_ready(&dec));
    test_result("Payload correct", dec.payload[0] == 0x12);
}

// =============================================================================
// MAIN
// =============================================================================
int main(void)
{
    printf("========================================\n");
    printf("   STREAMFRAME TEST SUITE\n");
    printf("========================================\n");

    test_basic_encode_decode();
    test_corrupted_crc();
    test_length_overflow();
    test_empty_payload();
    test_garbage_before_magic();
    test_reset_after_incomplete();

    printf("\n========================================\n");
    printf("   RÉSULTATS: %d passés, %d échoués\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
