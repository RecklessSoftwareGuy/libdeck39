#ifndef DECK39_ENGINE_H
#define DECK39_ENGINE_H

#include "deck.h"
#include <stdbool.h>
#include <stdint.h>

/**
 * @file engine.h
 * @brief Engine operations for libdeck39.
 */

/* Initializes a deck and saves it to the given filename. */
bool engine_init(const char *filename, bool with_jokers);

/* Shuffles the undrawn cards in the given deck file and saves it. */
bool engine_shuffle(const char *filename);

/* Peeks at the top card without modifying the file. */
Deck39_Card engine_peek(const char *filename);

/* Draws the top card, moves it to the bottom, decreases undrawn_count, and saves. */
Deck39_Card engine_draw(const char *filename);

/* Discards the top card, moves it to the bottom, decreases undrawn_count, and saves. */
bool engine_discard(const char *filename);

/* Gets the undrawn count for the requested file */
int engine_get_undrawn_count(const char *filename);

/* Resets the undrawn count to maximum (size) without shuffling */
bool engine_reset_undrawn(const char *filename);

#endif /* DECK39_ENGINE_H */
