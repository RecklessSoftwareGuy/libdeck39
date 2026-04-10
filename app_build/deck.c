#include "deck.h"
#include <stdlib.h>   /* rand() — caller must seed via srand() */
#include <stdio.h>    /* snprintf() for deck39_card_to_string */

/* ── Lifecycle ──────────────────────────────────────────────────────── */

void deck39_init(Deck39_Deck *deck, bool with_jokers) {
    if (!deck) return;

    deck->with_jokers = with_jokers;
    deck->top_index = 0;

    uint8_t index = 0;

    /* Populate 52 standard cards: 4 suits × 13 ranks */
    for (int suit = DECK39_SUIT_CLUBS; suit <= DECK39_SUIT_SPADES; suit++) {
        for (int rank = DECK39_RANK_ACE; rank <= DECK39_RANK_KING; rank++) {
            /* Bits 5-4: suit, Bits 3-0: rank */
            deck->cards[index].data = (uint8_t)(((suit & 0x03) << 4) | (rank & 0x0F));
            index++;
        }
    }

    /* Append 2 jokers if requested (data = 0x00, the DECK39_JOKER sentinel) */
    if (with_jokers) {
        deck->cards[index].data = DECK39_JOKER;
        index++;
        deck->cards[index].data = DECK39_JOKER;
        index++;
    }

    deck->size = index;
}

void deck39_reset(Deck39_Deck *deck) {
    if (!deck) return;
    deck->top_index = 0;
}

/* ── Operations ─────────────────────────────────────────────────────── */

void deck39_shuffle(Deck39_Deck *deck) {
    if (!deck || deck->size == 0) return;

    uint8_t remaining = deck->size - deck->top_index;
    if (remaining <= 1) return;

    /* Fisher-Yates: iterate backwards, swapping each position with a
     * uniformly random earlier (or equal) position. O(N) time, O(1) space. */
    for (uint8_t i = remaining - 1; i > 0; i--) {
        uint8_t j = (uint8_t)(rand() % (i + 1));
        uint8_t actual_i = deck->top_index + i;
        uint8_t actual_j = deck->top_index + j;

        Deck39_Card temp = deck->cards[actual_i];
        deck->cards[actual_i] = deck->cards[actual_j];
        deck->cards[actual_j] = temp;
    }
}

Deck39_Card deck39_draw(Deck39_Deck *deck) {
    Deck39_Card c = {0};
    if (!deck || deck39_is_empty(deck)) return c;
    c = deck->cards[deck->top_index];
    deck->top_index++;
    return c;
}

void deck39_discard(Deck39_Deck *deck) {
    if (!deck || deck39_is_empty(deck)) return;
    deck->top_index++;
}

Deck39_Card deck39_peek(const Deck39_Deck *deck) {
    Deck39_Card c = {0};
    if (!deck || deck39_is_empty(deck)) return c;
    return deck->cards[deck->top_index];
}

/* ── Queries ────────────────────────────────────────────────────────── */

uint8_t deck39_cards_remaining(const Deck39_Deck *deck) {
    if (!deck) return 0;
    return deck->size - deck->top_index;
}

bool deck39_is_empty(const Deck39_Deck *deck) {
    if (!deck) return true;
    return deck->top_index >= deck->size;
}

/* ── Formatting ─────────────────────────────────────────────────────── */

void deck39_card_to_string(Deck39_Card card, char *buffer, uint8_t size) {
    if (!buffer || size == 0) return;

    uint8_t suit = (card.data >> 4) & 0x03;
    uint8_t rank = card.data & 0x0F;

    static const char *suit_strs[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
    static const char *rank_strs[] = {
        "Joker", "Ace", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "Jack", "Queen", "King"
    };

    if (card.data == DECK39_JOKER) {
        /* 0x00 is the joker sentinel — suit and rank bits are both zero */
        snprintf(buffer, size, "Joker");
    } else if (rank >= 1 && rank <= 13) {
        snprintf(buffer, size, "%s of %s", rank_strs[rank], suit_strs[suit]);
    } else {
        snprintf(buffer, size, "Invalid Card");
    }
}

/* ── Encoding ───────────────────────────────────────────────────────── */

/**
 * Packing layout — every 4 cards (24 bits) fill exactly 3 bytes:
 *
 *   Card index (i % 4) | Byte operations
 *   ───────────────────┼──────────────────────────────────────
 *   0                  | byte[n]  |= (val << 2)
 *   1                  | byte[n]  |= (val >> 4); byte[n+1] |= (val << 4)
 *   2                  | byte[n]  |= (val >> 2); byte[n+1] |= (val << 6)
 *   3                  | byte[n]  |= val;        advance byte index
 */
void deck39_encode(const Deck39_Card *cards, uint8_t num_cards, uint8_t *packed) {
    if (!cards || !packed) return;

    uint32_t total_bytes = DECK39_PACKED_SIZE(num_cards);

    /* Zero the output buffer */
    for (uint32_t i = 0; i < total_bytes; i++) {
        packed[i] = 0;
    }

    uint32_t byte_idx = 0;
    for (uint8_t i = 0; i < num_cards; i++) {
        uint8_t v = cards[i].data & 0x3F; /* mask to 6 significant bits */
        uint8_t pos = i % 4;

        switch (pos) {
            case 0:
                packed[byte_idx] |= (uint8_t)(v << 2);
                break;
            case 1:
                packed[byte_idx] |= (uint8_t)(v >> 4);
                byte_idx++;
                if (byte_idx < total_bytes) {
                    packed[byte_idx] |= (uint8_t)(v << 4);
                }
                break;
            case 2:
                packed[byte_idx] |= (uint8_t)(v >> 2);
                byte_idx++;
                if (byte_idx < total_bytes) {
                    packed[byte_idx] |= (uint8_t)(v << 6);
                }
                break;
            case 3:
                packed[byte_idx] |= v;
                byte_idx++;
                break;
        }
    }
}

/* ── Decoding ───────────────────────────────────────────────────────── */

void deck39_decode(const uint8_t *packed, uint8_t num_cards, Deck39_Card *cards) {
    if (!packed || !cards) return;

    uint32_t byte_idx = 0;
    for (uint8_t i = 0; i < num_cards; i++) {
        uint8_t pos = i % 4;
        uint8_t v = 0;

        switch (pos) {
            case 0:
                v = (packed[byte_idx] >> 2) & 0x3F;
                break;
            case 1:
                v = (uint8_t)((packed[byte_idx] & 0x03) << 4);
                byte_idx++;
                v |= (packed[byte_idx] >> 4) & 0x0F;
                break;
            case 2:
                v = (uint8_t)((packed[byte_idx] & 0x0F) << 2);
                byte_idx++;
                v |= (packed[byte_idx] >> 6) & 0x03;
                break;
            case 3:
                v = packed[byte_idx] & 0x3F;
                byte_idx++;
                break;
        }
        cards[i].data = v;
    }
}
