/**
 * @file example_usage.c
 * @brief Example program demonstrating libdeck39 usage.
 *
 * Shows how to initialize a deck, shuffle it, encode it into the
 * compressed 39-byte format, decode it back, and verify integrity.
 *
 * Build:
 *   make example
 * Or manually:
 *   gcc -Wall -Wextra -Werror -std=c99 -Iapp_build \
 *       examples/example_usage.c libdeck39.a -o examples/example_usage
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deck.h"

static void print_separator(void) {
    printf("\033[1;34m====================================================\033[0m\n");
}

int main(void) {
    Deck39_Deck deck;
    uint8_t packed[DECK39_PACKED_52];
    Deck39_Card original[52];
    Deck39_Card decoded[52];
    char card_str[DECK39_CARD_STRING_SIZE];

    /* Seed the PRNG (required before deck39_shuffle) */
    srand((unsigned int)time(NULL));

    printf("\n\033[1;32m[+] libdeck39 Example — Encode/Decode Demo\033[0m\n");
    print_separator();

    /* 1. Initialize a standard 52-card deck (no jokers) */
    printf("[*] Initializing 52-card deck...");
    deck39_init(&deck, false);
    printf(" OK  (size=%u)\n", deck.size);

    /* 2. Shuffle */
    printf("[*] Shuffling with Fisher-Yates...");
    deck39_shuffle(&deck);
    printf(" OK\n");

    /* 3. Snapshot the shuffled order */
    for (int i = 0; i < 52; i++) {
        original[i] = deck.cards[i];
    }

    /* 4. Encode into 39 bytes */
    printf("[*] Encoding 52 cards into %d bytes...", DECK39_PACKED_52);
    deck39_encode(deck.cards, 52, packed);
    printf(" OK\n");

    /* 5. Decode back */
    printf("[*] Decoding %d bytes back to cards...", DECK39_PACKED_52);
    deck39_decode(packed, 52, decoded);
    printf(" OK\n");

    /* 6. Verify integrity */
    printf("[*] Verifying bit-perfect integrity...");
    int mismatches = 0;
    for (int i = 0; i < 52; i++) {
        if (original[i].data != decoded[i].data) {
            mismatches++;
        }
    }

    if (mismatches == 0) {
        printf("\n\033[1;32m[SUCCESS] 100%% bit-perfect recovery.\033[0m\n");
    } else {
        printf("\n\033[1;31m[FAILURE] %d mismatches found.\033[0m\n", mismatches);
        return 1;
    }

    /* 7. Print sample cards */
    print_separator();
    printf("\033[1;36mSample Cards (first 5):\033[0m\n");
    for (int i = 0; i < 5; i++) {
        deck39_card_to_string(decoded[i], card_str, sizeof(card_str));
        printf("  %d. %s\n", i + 1, card_str);
    }
    print_separator();

    return 0;
}
