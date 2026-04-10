#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <assert.h>
#include "deck.h"

/**
 * @file main.c
 * @brief Test harness for libdeck39.
 * 
 * This program initializes a 52-card deck, shuffles it, encodes the state 
 * into exactly 39 bytes, and затем decodes it to verify 100% bit-perfect integrity.
 */

#define COMPRESSED_SIZE 39
#define NUM_CARDS 52

void print_separator() {
    printf("\033[1;34m====================================================\033[0m\n");
}

int main() {
    Deck deck;
    uint8_t packed[COMPRESSED_SIZE];
    Card original_order[NUM_CARDS];
    Card decoded_order[NUM_CARDS];
    char card_str[32];

    // Seed the random number generator
    srand((unsigned int)time(NULL));

    printf("\n\033[1;32m[+] Starting libdeck39 Integrity Test Harness\033[0m\n");
    print_separator();

    // 1. Initialize Deck
    printf("[*] Initializing fresh 52-card deck...");
    init_deck(&deck);
    printf(" DONE.\n");

    // 2. Shuffle Deck
    printf("[*] Shuffling deck using Fisher-Yates...");
    shuffle_deck(&deck);
    printf(" DONE.\n");

    // Capture original shuffled order for verification
    for (int i = 0; i < NUM_CARDS; i++) {
        original_order[i] = deck.cards[i];
    }

    // 3. Encode Deck
    printf("[*] Encoding deck into %d bytes (6 bits/card)...", COMPRESSED_SIZE);
    encode_deck(deck.cards, NUM_CARDS, packed);
    printf(" DONE.\n");

    // 4. Decode Deck
    printf("[*] Decoding %d bytes back into card structures...", COMPRESSED_SIZE);
    decode_deck(packed, NUM_CARDS, decoded_order);
    printf(" DONE.\n");

    // 5. Assert Integrity
    printf("[*] Verifying data integrity...");
    int mismatch_count = 0;
    for (int i = 0; i < NUM_CARDS; i++) {
        if (original_order[i].data != decoded_order[i].data) {
            mismatch_count++;
        }
    }

    if (mismatch_count == 0) {
        printf("\n\033[1;32m[SUCCESS] Integrity check passed! 100%% bit-perfect recovery.\033[0m\n");
    } else {
        printf("\n\033[1;31m[FAILURE] Integrity check failed! Mismatches found: %d\033[0m\n", mismatch_count);
        print_separator();
        for (int i = 0; i < NUM_CARDS; i++) {
            if (original_order[i].data != decoded_order[i].data) {
                char orig[32], deco[32];
                card_to_string(original_order[i], orig);
                card_to_string(decoded_order[i], deco);
                printf("  Index %d: Original (%s) != Decoded (%s)\n", i, orig, deco);
            }
        }
        return 1;
    }

    print_separator();
    printf("\033[1;36mSample Cards (First 5):\033[0m\n");
    for (int i = 0; i < 5; i++) {
        card_to_string(decoded_order[i], card_str);
        printf("  %d: %s\n", i + 1, card_str);
    }
    print_separator();

    return 0;
}
