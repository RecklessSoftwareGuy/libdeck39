#include "engine.h"
#include <stdio.h>
#include <string.h>

/**
 * @file engine.c
 * @brief File-backed persistence engine for libdeck39.
 *
 * Each operation loads the deck from disk, delegates to the core
 * deck39_* library function, and writes the result back.
 *
 * File format: [packed_cards][top_index]
 *   - packed_cards: 39 bytes (52 cards) or 41 bytes (54 cards)
 *   - top_index:    1 byte (index of next card to draw)
 *   - Total:        40 or 42 bytes
 */

/* ── Internal I/O ───────────────────────────────────────────────────── */

/**
 * Loads a deck from disk. Returns true on success.
 * Uses a stack buffer — no malloc needed (max packed size is 41 bytes).
 */
static bool load_deck(const char *filename, Deck39_Deck *deck) {
    FILE *f = fopen(filename, "rb");
    if (!f) return false;

    /* Determine file size to infer deck size */
    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (file_size < 2) {
        fclose(f);
        return false;
    }

    long packed_size = file_size - 1; /* last byte is top_index */
    uint8_t size;

    if (packed_size == DECK39_PACKED_52) {
        size = 52;
    } else if (packed_size == DECK39_PACKED_54) {
        size = 54;
    } else {
        fclose(f);
        return false;
    }

    /* Stack buffer — 41 bytes max, no heap allocation needed */
    uint8_t buffer[DECK39_PACKED_54];

    if (fread(buffer, 1, (size_t)packed_size, f) != (size_t)packed_size) {
        fclose(f);
        return false;
    }

    uint8_t top_index;
    if (fread(&top_index, 1, 1, f) != 1) {
        fclose(f);
        return false;
    }

    fclose(f);

    /* Unpack into the deck structure */
    deck39_decode(buffer, size, deck->cards);
    deck->size = size;
    deck->with_jokers = (size == 54);
    deck->top_index = top_index;

    return true;
}

/**
 * Saves a deck to disk. Returns true on success.
 * Checks all fwrite return values to detect silent write failures.
 */
static bool save_deck(const char *filename, const Deck39_Deck *deck) {
    FILE *f = fopen(filename, "wb");
    if (!f) return false;

    uint32_t packed_size = DECK39_PACKED_SIZE(deck->size);

    /* Stack buffer — 41 bytes max */
    uint8_t buffer[DECK39_PACKED_54];
    memset(buffer, 0, sizeof(buffer));

    deck39_encode(deck->cards, deck->size, buffer);

    /* Write packed cards — check return value */
    if (fwrite(buffer, 1, packed_size, f) != packed_size) {
        fclose(f);
        return false;
    }

    /* Write top_index as the trailing byte */
    uint8_t top = deck->top_index;
    if (fwrite(&top, 1, 1, f) != 1) {
        fclose(f);
        return false;
    }

    fclose(f);
    return true;
}

/* ── Public API ─────────────────────────────────────────────────────── */

bool engine_init(const char *filename, bool with_jokers) {
    Deck39_Deck deck;
    deck39_init(&deck, with_jokers);
    return save_deck(filename, &deck);
}

bool engine_shuffle(const char *filename) {
    Deck39_Deck deck;
    if (!load_deck(filename, &deck)) return false;

    /* Delegate to the core library's Fisher-Yates implementation */
    deck39_shuffle(&deck);

    return save_deck(filename, &deck);
}

bool engine_peek(const char *filename, Deck39_Card *out) {
    if (!out) return false;

    Deck39_Deck deck;
    if (!load_deck(filename, &deck)) return false;
    if (deck39_is_empty(&deck)) return false;

    *out = deck39_peek(&deck);
    return true;
}

bool engine_draw(const char *filename, Deck39_Card *out) {
    if (!out) return false;

    Deck39_Deck deck;
    if (!load_deck(filename, &deck)) return false;
    if (deck39_is_empty(&deck)) return false;

    *out = deck39_draw(&deck);

    if (!save_deck(filename, &deck)) return false;
    return true;
}

bool engine_discard(const char *filename) {
    Deck39_Deck deck;
    if (!load_deck(filename, &deck)) return false;
    if (deck39_is_empty(&deck)) return false;

    deck39_discard(&deck);

    return save_deck(filename, &deck);
}

int engine_remaining(const char *filename) {
    Deck39_Deck deck;
    if (!load_deck(filename, &deck)) return -1;
    return (int)deck39_cards_remaining(&deck);
}

int engine_count(const char *filename) {
    Deck39_Deck deck;
    if (!load_deck(filename, &deck)) return -1;
    return (int)deck.size;
}

bool engine_reset(const char *filename) {
    Deck39_Deck deck;
    if (!load_deck(filename, &deck)) return false;

    deck39_reset(&deck);

    return save_deck(filename, &deck);
}
