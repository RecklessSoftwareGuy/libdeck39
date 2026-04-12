#ifndef DECK39_ENGINE_H
#define DECK39_ENGINE_H

#include "deck.h"
#include <stdbool.h>
#include <stdint.h>

/**
 * @file engine.h
 * @brief Persistence engine for libdeck39.
 *
 * Provides file-backed deck operations. Each function loads the deck
 * from a .cards file, performs the operation, and saves the result.
 *
 * File format: [packed_cards (39 or 41 bytes)][top_index (1 byte)]
 *   - 40 bytes total for a 52-card deck
 *   - 42 bytes total for a 54-card deck (with jokers)
 *
 * All card operations delegate to the core deck39_* library functions,
 * ensuring consistent behavior and O(1) draw/peek/discard via top_index.
 */

/**
 * @brief Initializes a fresh deck and saves it to a .cards file.
 * @param filename  Path to the output file.
 * @param with_jokers  If true, creates a 54-card deck; otherwise 52.
 * @return true on success, false on I/O error.
 */
bool engine_init(const char *filename, bool with_jokers);

/**
 * @brief Shuffles the undrawn cards in the saved deck.
 *
 * Delegates to deck39_shuffle() (Fisher-Yates). Only undrawn cards
 * (from top_index to size-1) are permuted.
 *
 * @param filename  Path to the .cards file.
 * @return true on success, false on I/O error or missing file.
 */
bool engine_shuffle(const char *filename);

/**
 * @brief Peeks at the top undrawn card without modifying the file.
 * @param filename  Path to the .cards file.
 * @param out       Output: the top card (only valid when returning true).
 * @return true if a card was peeked, false if deck is empty or file error.
 */
bool engine_peek(const char *filename, Deck39_Card *out);

/**
 * @brief Draws the top card, advancing the draw pointer.
 * @param filename  Path to the .cards file (modified on success).
 * @param out       Output: the drawn card (only valid when returning true).
 * @return true if a card was drawn, false if deck is empty or file error.
 */
bool engine_draw(const char *filename, Deck39_Card *out);

/**
 * @brief Discards the top card without returning it.
 * @param filename  Path to the .cards file (modified on success).
 * @return true if a card was discarded, false if empty or file error.
 */
bool engine_discard(const char *filename);

/**
 * @brief Returns the number of undrawn cards remaining.
 * @param filename  Path to the .cards file.
 * @return Card count (0–54), or -1 on file error.
 */
int engine_remaining(const char *filename);

/**
 * @brief Returns the total deck size (52 or 54).
 * @param filename  Path to the .cards file.
 * @return Deck size, or -1 on file error.
 */
int engine_count(const char *filename);

/**
 * @brief Resets the draw pointer to the top without altering card order.
 * @param filename  Path to the .cards file (modified on success).
 * @return true on success, false on file error.
 */
bool engine_reset(const char *filename);

#endif /* DECK39_ENGINE_H */
