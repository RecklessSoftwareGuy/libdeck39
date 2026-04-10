#ifndef DECK_H
#define DECK_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file deck.h
 * @brief 6-Bit Card Schema Library for optimized memory representations.
 *
 * This API provides O(1) structures and methods for manipulating a standard deck
 * of cards, as well as encoding exactly 52 cards into a tightly packed 39-byte array.
 */

/**
 * @enum Suit
 * @brief Representation of the card suit.
 * Occurs in bits 5 and 4.
 */
typedef enum {
    SUIT_CLUBS = 0,    /**< 0b00 */
    SUIT_DIAMONDS = 1, /**< 0b01 */
    SUIT_HEARTS = 2,   /**< 0b10 */
    SUIT_SPADES = 3    /**< 0b11 */
} Suit;

/**
 * @enum Rank
 * @brief Representation of the card rank.
 * Occurs in bits 3 to 0. 1=Ace, 11=Jack, 12=Queen, 13=King.
 */
typedef enum {
    RANK_ACE = 1,
    RANK_2, RANK_3, RANK_4, RANK_5, RANK_6, RANK_7, RANK_8, RANK_9, RANK_10,
    RANK_JACK = 11,
    RANK_QUEEN = 12,
    RANK_KING = 13,
    RANK_BLACK_JOKER = 14,
    RANK_RED_JOKER = 15
} Rank;

/**
 * @struct Card
 * @brief In-memory byte wrapper for a single card structure.
 * 
 * Top 2 bits are empty (00). Next 2 bits for Suit. Lower 4 bits for Rank.
 */
typedef struct {
    uint8_t data;
} Card;

/**
 * @struct Deck
 * @brief Operational stack-based deck.
 *
 * Contains up to 54 cards, avoiding dynamic memory allocation.
 * Includes a top pointer for O(1) drawing.
 */
typedef struct {
    Card cards[54];
    uint8_t top_index; /**< Index pointing to the next card to be drawn. Ranges from 0 to size. */
    uint8_t size;      /**< Current initialized size of the deck (e.g. 52 or 54) */
} Deck;

/**
 * @brief Initializes a fresh 52-card standard deck (no jokers).
 * @param deck Pointer to the Deck structure.
 */
void init_deck(Deck *deck);

/**
 * @brief Shuffles the valid, undrawn cards in the deck using the Fisher-Yates algorithm.
 * @param deck Pointer to the Deck structure. Time complexity O(N) based on remaining size.
 */
void shuffle_deck(Deck *deck);

/**
 * @brief Draws the top card from the deck, functionally removing it.
 * @param deck Pointer to the Deck structure. Time complexity O(1).
 * @return The drawn card. If the deck is empty, returns a card with data=0.
 */
Card draw_card(Deck *deck);

/**
 * @brief Peeks at the top card without removing it.
 * @param deck Pointer to the Deck structure. Time complexity O(1).
 * @return The top card. If empty, returns data=0.
 */
Card peek_card(const Deck *deck);

/**
 * @brief Gets the number of remaining cards to be drawn.
 * @param deck Pointer to the Deck structure. Time complexity O(1).
 * @return Number of available cards. 
 */
uint8_t cards_remaining(const Deck *deck);

/**
 * @brief Checks if the deck is fully drawn / out of cards.
 * @param deck Pointer to the Deck structure. Time complexity O(1).
 * @return true if empty, false otherwise.
 */
bool is_empty(const Deck *deck);

/**
 * @brief Resets the deck state allowing re-draws without altering shuffle order.
 * @param deck Pointer to the Deck structure. Time complexity O(1).
 */
void reset_deck(Deck *deck);

/**
 * @brief Converts a given card into a readable string format.
 * @param card The Card to translate.
 * @param buffer A char buffer array provided by caller (minimum size 32 bytes).
 */
void card_to_string(Card card, char *buffer);

/**
 * @brief Unpacked to 6-bit tight array encode operation.
 * @param unpacked_cards Array of Card structures (top 2 bits ignored).
 * @param num_cards Number of cards to package.
 * @param packed_buffer Allocated buffer large enough to hold `ceil((num_cards * 6) / 8.0)` bytes.
 */
void encode_deck(const Card *unpacked_cards, uint8_t num_cards, uint8_t *packed_buffer);

/**
 * @brief Packed 6-bit array to standard struct extraction.
 * @param packed_buffer The optimized packed binary array.
 * @param num_cards Number of cards to extract.
 * @param unpacked_cards Pre-allocated array capable of holding `num_cards` Card structures.
 */
void decode_deck(const uint8_t *packed_buffer, uint8_t num_cards, Card *unpacked_cards);

#endif // DECK_H
