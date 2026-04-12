/**
 * @file test_deck.c
 * @brief Assertion-based test suite for libdeck39 core and engine.
 *
 * Tests cover:
 *   [1-7]  Core deck39_* library functions
 *   [8-12] Engine persistence layer (file I/O round-trips)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include "deck.h"
#include "engine.h"

/* Temp file used by engine tests — cleaned up at the end */
#define TEST_FILE "tests/_test_tmp.cards"

/* ═══════════════════════════════════════════════════════════════════════
 *  CORE LIBRARY TESTS
 * ═══════════════════════════════════════════════════════════════════════ */

/* ── Test 1: 52-card encode/decode round-trip ────────────────────────── */

static void test_encode_decode_52(void) {
    printf("  [1]  52-card encode/decode round-trip...");

    Deck39_Card original[52];
    uint8_t packed[DECK39_PACKED_52];
    Deck39_Card decoded[52];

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

/* ── Test 2: 54-card encode/decode round-trip ────────────────────────── */

static void test_encode_decode_54(void) {
    printf("  [2]  54-card encode/decode round-trip...");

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

/* ── Test 3: Deck lifecycle ──────────────────────────────────────────── */

static void test_deck_lifecycle(void) {
    printf("  [3]  Deck lifecycle (init/draw/peek/reset)...");

    Deck39_Deck deck;
    deck39_init(&deck, false);

    assert(deck.size == 52);
    assert(deck.with_jokers == false);
    assert(deck39_cards_remaining(&deck) == 52);
    assert(deck39_is_empty(&deck) == false);

    Deck39_Card top = deck39_peek(&deck);
    char buf[DECK39_CARD_STRING_SIZE];
    deck39_card_to_string(top, buf, sizeof(buf));
    assert(strcmp(buf, "Ace of Clubs") == 0);

    deck39_draw(&deck);
    assert(deck39_cards_remaining(&deck) == 51);

    srand((unsigned int)time(NULL));
    deck39_shuffle(&deck);
    assert(deck39_cards_remaining(&deck) == 51);

    deck39_reset(&deck);
    assert(deck39_cards_remaining(&deck) == 52);

    printf(" PASS\n");
}

/* ── Test 4: Joker initialization ────────────────────────────────────── */

static void test_joker_init(void) {
    printf("  [4]  Joker initialization (54-card deck)...");

    Deck39_Deck deck;
    deck39_init(&deck, true);

    assert(deck.size == 54);
    assert(deck.with_jokers == true);
    assert(deck39_cards_remaining(&deck) == 54);

    assert(deck.cards[52].data == DECK39_JOKER);
    assert(deck.cards[53].data == DECK39_JOKER);

    char buf[DECK39_CARD_STRING_SIZE];
    deck39_card_to_string(deck.cards[52], buf, sizeof(buf));
    assert(strcmp(buf, "Joker") == 0);

    printf(" PASS\n");
}

/* ── Test 5: card_to_string formatting ───────────────────────────────── */

static void test_card_to_string(void) {
    printf("  [5]  card_to_string formatting...");

    char buf[DECK39_CARD_STRING_SIZE];

    Deck39_Card ace_spades = { .data = 0x31 };
    deck39_card_to_string(ace_spades, buf, sizeof(buf));
    assert(strcmp(buf, "Ace of Spades") == 0);

    Deck39_Card king_hearts = { .data = 0x2D };
    deck39_card_to_string(king_hearts, buf, sizeof(buf));
    assert(strcmp(buf, "King of Hearts") == 0);

    Deck39_Card joker = { .data = DECK39_JOKER };
    deck39_card_to_string(joker, buf, sizeof(buf));
    assert(strcmp(buf, "Joker") == 0);

    printf(" PASS\n");
}

/* ── Test 6: Full shuffled deck encode/decode ────────────────────────── */

static void test_full_deck_round_trip(void) {
    printf("  [6]  Full shuffled deck encode/decode integrity...");

    Deck39_Deck deck;
    deck39_init(&deck, false);
    srand(42);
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

/* ── Test 7: Empty deck behavior ─────────────────────────────────────── */

static void test_empty_deck(void) {
    printf("  [7]  Empty deck edge cases...");

    Deck39_Deck deck;
    deck39_init(&deck, false);

    for (int i = 0; i < 52; i++) {
        Deck39_Card c = deck39_draw(&deck);
        (void)c;
    }

    assert(deck39_is_empty(&deck) == true);
    assert(deck39_cards_remaining(&deck) == 0);

    Deck39_Card sentinel = deck39_draw(&deck);
    assert(sentinel.data == 0);

    Deck39_Card peek = deck39_peek(&deck);
    assert(peek.data == 0);

    printf(" PASS\n");
}

/* ── Test 8: Discard operation ───────────────────────────────────────── */

static void test_discard(void) {
    printf("  [8]  Discard operation...");

    Deck39_Deck deck;
    deck39_init(&deck, false);

    assert(deck39_cards_remaining(&deck) == 52);

    deck39_discard(&deck);
    assert(deck39_cards_remaining(&deck) == 51);

    /* Discard should skip a card — peek should now return 2 of Clubs */
    Deck39_Card top = deck39_peek(&deck);
    char buf[DECK39_CARD_STRING_SIZE];
    deck39_card_to_string(top, buf, sizeof(buf));
    assert(strcmp(buf, "2 of Clubs") == 0);

    printf(" PASS\n");
}

/* ═══════════════════════════════════════════════════════════════════════
 *  ENGINE PERSISTENCE TESTS
 * ═══════════════════════════════════════════════════════════════════════ */

/* ── Test 9: Engine init + remaining + count ─────────────────────────── */

static void test_engine_init(void) {
    printf("  [9]  Engine init/remaining/count...");

    assert(engine_init(TEST_FILE, false) == true);
    assert(engine_remaining(TEST_FILE) == 52);
    assert(engine_count(TEST_FILE) == 52);

    /* Reinit with jokers */
    assert(engine_init(TEST_FILE, true) == true);
    assert(engine_remaining(TEST_FILE) == 54);
    assert(engine_count(TEST_FILE) == 54);

    /* Reset back to 52 for subsequent tests */
    assert(engine_init(TEST_FILE, false) == true);

    printf(" PASS\n");
}

/* ── Test 10: Engine peek + draw persistence ─────────────────────────── */

static void test_engine_draw(void) {
    printf("  [10] Engine peek/draw persistence...");

    /* Fresh deck — peek should return Ace of Clubs */
    assert(engine_init(TEST_FILE, false) == true);

    Deck39_Card c;
    assert(engine_peek(TEST_FILE, &c) == true);

    char buf[DECK39_CARD_STRING_SIZE];
    deck39_card_to_string(c, buf, sizeof(buf));
    assert(strcmp(buf, "Ace of Clubs") == 0);

    /* Draw should return the same card and persist the change */
    assert(engine_draw(TEST_FILE, &c) == true);
    deck39_card_to_string(c, buf, sizeof(buf));
    assert(strcmp(buf, "Ace of Clubs") == 0);
    assert(engine_remaining(TEST_FILE) == 51);

    /* Next peek should be 2 of Clubs */
    assert(engine_peek(TEST_FILE, &c) == true);
    deck39_card_to_string(c, buf, sizeof(buf));
    assert(strcmp(buf, "2 of Clubs") == 0);

    printf(" PASS\n");
}

/* ── Test 11: Engine discard + reset ─────────────────────────────────── */

static void test_engine_discard_reset(void) {
    printf("  [11] Engine discard/reset persistence...");

    assert(engine_init(TEST_FILE, false) == true);

    /* Discard top card */
    assert(engine_discard(TEST_FILE) == true);
    assert(engine_remaining(TEST_FILE) == 51);

    /* Reset should restore all 52 */
    assert(engine_reset(TEST_FILE) == true);
    assert(engine_remaining(TEST_FILE) == 52);

    printf(" PASS\n");
}

/* ── Test 12: Engine shuffle preserves count ─────────────────────────── */

static void test_engine_shuffle(void) {
    printf("  [12] Engine shuffle persistence...");

    assert(engine_init(TEST_FILE, false) == true);

    /* Draw 2, then shuffle — remaining should stay at 50 */
    Deck39_Card c;
    assert(engine_draw(TEST_FILE, &c) == true);
    assert(engine_draw(TEST_FILE, &c) == true);
    assert(engine_remaining(TEST_FILE) == 50);

    assert(engine_shuffle(TEST_FILE) == true);
    assert(engine_remaining(TEST_FILE) == 50);

    printf(" PASS\n");
}

/* ── Main ───────────────────────────────────────────────────────────── */

int main(void) {
    srand((unsigned int)time(NULL));

    printf("\n=== deck_engine Test Suite ===\n\n");
    printf("--- Core Library ---\n");
    test_encode_decode_52();
    test_encode_decode_54();
    test_deck_lifecycle();
    test_joker_init();
    test_card_to_string();
    test_full_deck_round_trip();
    test_empty_deck();
    test_discard();

    printf("\n--- Engine Persistence ---\n");
    test_engine_init();
    test_engine_draw();
    test_engine_discard_reset();
    test_engine_shuffle();

    /* Cleanup temp file */
    remove(TEST_FILE);

    printf("\n=== ALL 12 TESTS PASSED ===\n\n");
    return 0;
}
