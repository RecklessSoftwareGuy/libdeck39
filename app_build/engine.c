#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Loads the deck from the specified file.
 * Returns true if successful. The count of undrawn cards is written into `out_undrawn`.
 */
static bool load_deck(const char *filename, Deck39_Deck *deck, uint8_t *out_undrawn) {
    FILE *f = fopen(filename, "rb");
    if (!f) return false;

    // Read all bytes to find out sizes
    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (file_size < 1) {
        fclose(f);
        return false;
    }

    // Determine deck size from file length.
    // 52 cards = 39 bytes + 1 byte pointer = 40 bytes.
    // 54 cards = 41 bytes + 1 byte pointer = 42 bytes.
    uint8_t size = 0;
    long packed_size = file_size - 1;
    if (packed_size == DECK39_PACKED_52) {
        size = 52;
    } else if (packed_size == DECK39_PACKED_54) {
        size = 54;
    } else {
        // Unknown or invalid file size
        fclose(f);
        return false;
    }

    uint8_t *buffer = malloc(packed_size);
    if (!buffer) {
        fclose(f);
        return false;
    }

    if (fread(buffer, 1, packed_size, f) != (size_t)packed_size) {
        free(buffer);
        fclose(f);
        return false;
    }

    uint8_t undrawn;
    if (fread(&undrawn, 1, 1, f) != 1) {
        free(buffer);
        fclose(f);
        return false;
    }

    fclose(f);

    deck39_decode(buffer, size, deck->cards);
    deck->size = size;
    deck->with_jokers = (size == 54);
    deck->top_index = 0; // engine uses 0 as top always, undrawn controls how many are active

    *out_undrawn = undrawn;
    free(buffer);
    return true;
}

/**
 * Saves the deck back to the specified file along with the undrawn pointer.
 */
static bool save_deck(const char *filename, const Deck39_Deck *deck, uint8_t undrawn) {
    FILE *f = fopen(filename, "wb");
    if (!f) return false;

    uint32_t packed_size = DECK39_PACKED_SIZE(deck->size);
    uint8_t *buffer = calloc(1, packed_size);
    if (!buffer) {
        fclose(f);
        return false;
    }

    deck39_encode(deck->cards, deck->size, buffer);
    
    fwrite(buffer, 1, packed_size, f);
    fwrite(&undrawn, 1, 1, f);

    free(buffer);
    fclose(f);
    return true;
}

bool engine_init(const char *filename, bool with_jokers) {
    Deck39_Deck deck;
    deck39_init(&deck, with_jokers);
    return save_deck(filename, &deck, deck.size);
}

bool engine_shuffle(const char *filename) {
    Deck39_Deck deck;
    uint8_t undrawn;
    if (!load_deck(filename, &deck, &undrawn)) return false;

    if (undrawn > 1) {
        // We only shuffle the undrawn cards (indices 0 to undrawn - 1)
        // using Fisher-Yates approach.
        for (uint8_t i = undrawn - 1; i > 0; i--) {
            uint8_t j = (uint8_t)(rand() % (i + 1));
            Deck39_Card temp = deck.cards[i];
            deck.cards[i] = deck.cards[j];
            deck.cards[j] = temp;
        }
    }

    return save_deck(filename, &deck, undrawn);
}

Deck39_Card engine_peek(const char *filename) {
    Deck39_Deck deck;
    uint8_t undrawn;
    Deck39_Card invalid = {0};

    if (!load_deck(filename, &deck, &undrawn)) return invalid;
    if (undrawn == 0) return invalid;

    return deck.cards[0];
}

Deck39_Card engine_draw(const char *filename) {
    Deck39_Deck deck;
    uint8_t undrawn;
    Deck39_Card invalid = {0};

    if (!load_deck(filename, &deck, &undrawn)) return invalid;
    if (undrawn == 0) return invalid;

    Deck39_Card drawn = deck.cards[0];
    
    // Move the drawn card to the bottom, right before the previously drawn cards.
    // The previously drawn cards are from index `undrawn` to `size - 1`.
    // Valid undrawn cards are 0 to `undrawn - 1`.
    // So we shift cards 1 to `undrawn - 1` left by 1, and put the drawn card at `undrawn - 1`.
    for (uint8_t i = 1; i < deck.size; i++) {
        deck.cards[i - 1] = deck.cards[i];
    }
    deck.cards[deck.size - 1] = drawn;
    
    undrawn--;
    save_deck(filename, &deck, undrawn);
    return drawn;
}

bool engine_discard(const char *filename) {
    Deck39_Deck deck;
    uint8_t undrawn;

    if (!load_deck(filename, &deck, &undrawn)) return false;
    if (undrawn == 0) return false;

    Deck39_Card discarded = deck.cards[0];
    
    // Shift top card to bottom
    for (uint8_t i = 1; i < deck.size; i++) {
        deck.cards[i - 1] = deck.cards[i];
    }
    deck.cards[deck.size - 1] = discarded;
    
    undrawn--;
    return save_deck(filename, &deck, undrawn);
}

int engine_get_undrawn_count(const char *filename) {
    Deck39_Deck deck;
    uint8_t undrawn;
    if (!load_deck(filename, &deck, &undrawn)) return -1;
    return undrawn;
}

bool engine_reset_undrawn(const char *filename) {
    Deck39_Deck deck;
    uint8_t undrawn;
    if (!load_deck(filename, &deck, &undrawn)) return false;

    return save_deck(filename, &deck, deck.size);
}
