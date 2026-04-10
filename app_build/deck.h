#ifndef DECK39_H
#define DECK39_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file deck.h
 * @brief libdeck39 — 6-Bit Card Encoding Library.
 *
 * A zero-allocation C99 library for representing a standard deck of playing
 * cards and compressing it into a tightly packed 6-bit-per-card binary format.
 *
 * All public symbols are prefixed with deck39_ (functions) or DECK39_
 * (types, enums, macros) to avoid namespace collisions when linked into
 * larger projects.
 *
 * @note Jokers are represented by the sentinel value 0x00 (all 6 bits zero).
 *       Set the with_jokers parameter in deck39_init() to include 2 jokers.
 */

/* ── Macros ─────────────────────────────────────────────────────────── */

/** @brief Minimum buffer size for deck39_card_to_string() output. */
#define DECK39_CARD_STRING_SIZE 32

/** @brief Computes the packed byte count for N cards at 6 bits each. */
#define DECK39_PACKED_SIZE(n) (((n) * 6 + 7) / 8)

/** @brief Packed size for a standard 52-card deck (39 bytes). */
#define DECK39_PACKED_52 39

/** @brief Packed size for a 54-card deck with jokers (41 bytes). */
#define DECK39_PACKED_54 41

/** @brief 6-bit sentinel value representing a Joker card. */
#define DECK39_JOKER 0

/* ── Enums ──────────────────────────────────────────────────────────── */

/**
 * @enum Deck39_Suit
 * @brief Card suit, encoded in bits 5–4 of the 6-bit representation.
 */
typedef enum {
    DECK39_SUIT_CLUBS    = 0, /**< 0b00 */
    DECK39_SUIT_DIAMONDS = 1, /**< 0b01 */
    DECK39_SUIT_HEARTS   = 2, /**< 0b10 */
    DECK39_SUIT_SPADES   = 3  /**< 0b11 */
} Deck39_Suit;

/**
 * @enum Deck39_Rank
 * @brief Card rank, encoded in bits 3–0. Range: 1 (Ace) to 13 (King).
 */
typedef enum {
    DECK39_RANK_ACE   = 1,
    DECK39_RANK_2     = 2,
    DECK39_RANK_3     = 3,
    DECK39_RANK_4     = 4,
    DECK39_RANK_5     = 5,
    DECK39_RANK_6     = 6,
    DECK39_RANK_7     = 7,
    DECK39_RANK_8     = 8,
    DECK39_RANK_9     = 9,
    DECK39_RANK_10    = 10,
    DECK39_RANK_JACK  = 11,
    DECK39_RANK_QUEEN = 12,
    DECK39_RANK_KING  = 13
} Deck39_Rank;

/* ── Structures ─────────────────────────────────────────────────────── */

/**
 * @struct Deck39_Card
 * @brief In-memory byte wrapper for a single card.
 *
 * Bit layout (6 significant bits within a uint8_t):
 *   [00 | SS | RRRR]
 *     Bits 7–6: unused (always 0)
 *     Bits 5–4: Suit  (Deck39_Suit)
 *     Bits 3–0: Rank  (Deck39_Rank)
 *
 * A value of 0x00 (all bits zero) represents a Joker.
 */
typedef struct {
    uint8_t data;
} Deck39_Card;

/**
 * @struct Deck39_Deck
 * @brief Stack-based deck with O(1) draw operations.
 *
 * Holds up to 54 cards (52 standard + 2 jokers) with zero dynamic allocation.
 * The with_jokers flag determines whether jokers are included during init.
 */
typedef struct {
    Deck39_Card cards[54];
    uint8_t top_index;    /**< Index of the next card to draw. Range: [0, size]. */
    uint8_t size;         /**< Total initialized cards (52 or 54). */
    bool    with_jokers;  /**< True if deck was initialized with jokers. */
} Deck39_Deck;

/* ── Lifecycle ──────────────────────────────────────────────────────── */

/**
 * @brief Initializes a deck of playing cards.
 *
 * Populates the deck with 52 standard cards (Ace–King × 4 suits).
 * If with_jokers is true, appends 2 Joker cards (data = 0x00) for a
 * total of 54 cards.
 *
 * @param deck         Pointer to the Deck structure.
 * @param with_jokers  If true, include 2 Jokers (54 cards); otherwise 52.
 */
void deck39_init(Deck39_Deck *deck, bool with_jokers);

/**
 * @brief Resets the draw pointer to the top without altering card order.
 * @param deck Pointer to the Deck structure. Time complexity: O(1).
 */
void deck39_reset(Deck39_Deck *deck);

/* ── Operations ─────────────────────────────────────────────────────── */

/**
 * @brief Shuffles undrawn cards in-place using the Fisher-Yates algorithm.
 *
 * Only cards from top_index to size-1 are shuffled; already-drawn cards
 * are left untouched.
 *
 * @param deck Pointer to the Deck structure. Time complexity: O(N).
 * @note  Caller must seed the PRNG via srand() before first use.
 */
void deck39_shuffle(Deck39_Deck *deck);

/**
 * @brief Draws (removes) the top card from the deck.
 * @param deck Pointer to the Deck structure. Time complexity: O(1).
 * @return The drawn card, or {.data = 0} if the deck is empty.
 */
Deck39_Card deck39_draw(Deck39_Deck *deck);

/**
 * @brief Discards (removes) the top card from the deck without returning it.
 * @param deck Pointer to the Deck structure. Time complexity: O(1).
 */
void deck39_discard(Deck39_Deck *deck);

/**
 * @brief Peeks at the top card without removing it.
 * @param deck Pointer to the Deck structure. Time complexity: O(1).
 * @return The top card, or {.data = 0} if empty.
 */
Deck39_Card deck39_peek(const Deck39_Deck *deck);

/* ── Queries ────────────────────────────────────────────────────────── */

/**
 * @brief Returns the number of undrawn cards remaining.
 * @param deck Pointer to the Deck structure. Time complexity: O(1).
 * @return Card count, or 0 if deck is NULL.
 */
uint8_t deck39_cards_remaining(const Deck39_Deck *deck);

/**
 * @brief Checks whether all cards have been drawn.
 * @param deck Pointer to the Deck structure. Time complexity: O(1).
 * @return true if empty or deck is NULL, false otherwise.
 */
bool deck39_is_empty(const Deck39_Deck *deck);

/* ── Formatting ─────────────────────────────────────────────────────── */

/**
 * @brief Writes a human-readable card name into the provided buffer.
 *
 * Output examples: "Ace of Spades", "10 of Hearts", "Joker", "Invalid Card".
 *
 * @param card   The card to describe.
 * @param buffer Caller-allocated output buffer.
 * @param size   Size of the buffer in bytes (minimum DECK39_CARD_STRING_SIZE).
 */
void deck39_card_to_string(Deck39_Card card, char *buffer, uint8_t size);

/* ── Encoding / Decoding ────────────────────────────────────────────── */

/**
 * @brief Packs an array of cards into a 6-bit-per-card byte stream.
 *
 * Every 4 cards are woven into exactly 3 bytes (4 × 6 = 24 bits = 3 bytes).
 * For 52 cards the output is exactly 39 bytes; for 54 cards, 41 bytes.
 * Use the DECK39_PACKED_SIZE(n) macro to compute the required buffer size.
 *
 * @param cards      Input array of Card structures.
 * @param num_cards  Number of cards to encode.
 * @param packed     Output buffer; must hold at least DECK39_PACKED_SIZE(num_cards) bytes.
 */
void deck39_encode(const Deck39_Card *cards, uint8_t num_cards, uint8_t *packed);

/**
 * @brief Unpacks a 6-bit-per-card byte stream back into Card structures.
 *
 * @param packed     The packed binary array.
 * @param num_cards  Number of cards to extract.
 * @param cards      Pre-allocated output array of at least num_cards elements.
 */
void deck39_decode(const uint8_t *packed, uint8_t num_cards, Deck39_Card *cards);

#endif /* DECK39_H */
