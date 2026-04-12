/**
 * @file test_deck.c
 * @brief Assertion-based test suite for libdeck39.
 *
 * Exercises the full public API: init, shuffle, draw, peek, reset,
 * encode/decode round-trip, card_to_string, and joker support.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include "deck.h"

/* ── Test: 52-card encode/decode round-trip ──────────────────────────── */

static void test_encode_decode_52(void) {
    printf("  [1] 52-card encode/decode round-trip...");

    Deck39_Card original[52];
    uint8_t packed[DECK39_PACKED_52];
    Deck39_Card decoded[52];

    /* Fill with sequential 6-bit values 0–51 */
    for (int i = 0; i < 52; i++) {
        original[i].data = (uint8_t)(i & 0x3F);
    }

    deck39_encode(original, 52, packed);
    deck39_decode(packed, 52, decoded);

    for (int i = 0; i < 52; i++) {
        assert(original[i].data == decoded[i].data);
    }

    printf(" PASS\n");
}

/* ── Test: 54-card encode/decode round-trip ──────────────────────────── */

static void test_encode_decode_54(void) {
    printf("  [2] 54-card encode/decode round-trip...");

    Deck39_Card original[54];
    uint8_t packed[DECK39_PACKED_54];
    Deck39_Card decoded[54];

    for (int i = 0; i < 54; i++) {
        original[i].data = (uint8_t)(i & 0x3F);
    }

    deck39_encode(original, 54, packed);
    deck39_decode(packed, 54, decoded);

    for (int i = 0; i < 54; i++) {
        assert(original[i].data == decoded[i].data);
    }

    printf(" PASS\n");
}

/* ── Test: Deck lifecycle (init, draw, peek, remaining, reset) ───── */

static void test_deck_lifecycle(void) {
    printf("  [3] Deck lifecycle (init/draw/peek/reset)...");

    Deck39_Deck deck;
    deck39_init(&deck, false);

    assert(deck.size == 52);
    assert(deck.with_jokers == false);
    assert(deck39_cards_remaining(&deck) == 52);
    assert(deck39_is_empty(&deck) == false);

    /* Peek should return Ace of Clubs (first card initialized) */
    Deck39_Card top = deck39_peek(&deck);
    char buf[DECK39_CARD_STRING_SIZE];
    deck39_card_to_string(top, buf, sizeof(buf));
    assert(strcmp(buf, "Ace of Clubs") == 0);

    /* Draw one card */
    deck39_draw(&deck);
    assert(deck39_cards_remaining(&deck) == 51);

    /* Shuffle remaining 51 cards */
    srand((unsigned int)time(NULL));
    deck39_shuffle(&deck);
    assert(deck39_cards_remaining(&deck) == 51); /* shuffle doesn't change count */

    /* Reset returns all cards */
    deck39_reset(&deck);
    assert(deck39_cards_remaining(&deck) == 52);

    printf(" PASS\n");
}

/* ── Test: Joker initialization ──────────────────────────────────────── */

static void test_joker_init(void) {
    printf("  [4] Joker initialization (54-card deck)...");

    Deck39_Deck deck;
    deck39_init(&deck, true);

    assert(deck.size == 54);
    assert(deck.with_jokers == true);
    assert(deck39_cards_remaining(&deck) == 54);

    /* Last two cards should be jokers (data == DECK39_JOKER == 0) */
    assert(deck.cards[52].data == DECK39_JOKER);
    assert(deck.cards[53].data == DECK39_JOKER);

    /* Verify joker string output */
    char buf[DECK39_CARD_STRING_SIZE];
    deck39_card_to_string(deck.cards[52], buf, sizeof(buf));
    assert(strcmp(buf, "Joker") == 0);

    printf(" PASS\n");
}

/* ── Test: card_to_string edge cases ─────────────────────────────────── */

static void test_card_to_string(void) {
    printf("  [5] card_to_string formatting...");

    char buf[DECK39_CARD_STRING_SIZE];

    /* Ace of Spades: suit=3(0b11), rank=1 → data = (3 << 4) | 1 = 0x31 */
    Deck39_Card ace_spades = { .data = 0x31 };
    deck39_card_to_string(ace_spades, buf, sizeof(buf));
    assert(strcmp(buf, "Ace of Spades") == 0);

    /* King of Hearts: suit=2(0b10), rank=13 → data = (2 << 4) | 13 = 0x2D */
    Deck39_Card king_hearts = { .data = 0x2D };
    deck39_card_to_string(king_hearts, buf, sizeof(buf));
    assert(strcmp(buf, "King of Hearts") == 0);

    /* Joker: data = 0 */
    Deck39_Card joker = { .data = DECK39_JOKER };
    deck39_card_to_string(joker, buf, sizeof(buf));
    assert(strcmp(buf, "Joker") == 0);

    printf(" PASS\n");
}

/* ── Test: Full deck encode/decode integrity ─────────────────────────── */

static void test_full_deck_round_trip(void) {
    printf("  [6] Full shuffled deck encode/decode integrity...");

    Deck39_Deck deck;
    deck39_init(&deck, false);

    srand(42); /* deterministic seed for reproducibility */
    deck39_shuffle(&deck);

    Deck39_Card original[52];
    for (int i = 0; i < 52; i++) {
        original[i] = deck.cards[i];
    }

    uint8_t packed[DECK39_PACKED_52];
    deck39_encode(original, 52, packed);

    Deck39_Card decoded[52];
    deck39_decode(packed, 52, decoded);

    for (int i = 0; i < 52; i++) {
        assert(original[i].data == decoded[i].data);
    }

    printf(" PASS\n");
}

/* ── Test: Empty deck behavior ───────────────────────────────────────── */

static void test_empty_deck(void) {
    printf("  [7] Empty deck edge cases...");

    Deck39_Deck deck;
    deck39_init(&deck, false);

    /* Draw all 52 cards */
    for (int i = 0; i < 52; i++) {
        Deck39_Card c = deck39_draw(&deck);
        (void)c; /* suppress unused warning */
    }

    assert(deck39_is_empty(&deck) == true);
    assert(deck39_cards_remaining(&deck) == 0);

    /* Drawing from empty deck returns sentinel */
    Deck39_Card sentinel = deck39_draw(&deck);
    assert(sentinel.data == 0);

    /* Peek from empty deck returns sentinel */
    Deck39_Card peek = deck39_peek(&deck);
    assert(peek.data == 0);

    printf(" PASS\n");
}

/* ── Main ───────────────────────────────────────────────────────────── */

int main(void) {
    printf("\n=== libdeck39 Test Suite ===\n\n");

    test_encode_decode_52();
    test_encode_decode_54();
    test_deck_lifecycle();
    test_joker_init();
    test_card_to_string();
    test_full_deck_round_trip();
    test_empty_deck();

    printf("\n=== ALL 7 TESTS PASSED ===\n\n");
    return 0;
}
