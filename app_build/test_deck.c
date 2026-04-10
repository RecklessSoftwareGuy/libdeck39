#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include "deck.h"

void test_sequential_pack_unpack() {
    printf("Running Sequential Pack/Unpack Test...\n");
    Card unpacked[52];
    uint8_t packed[39];
    Card repacked[52];
    
    // Generate 52 sequential values (just using generic integers 0 to 51)
    // "Always generate a dummy array of 52 sequential values"
    for (int i = 0; i < 52; i++) {
        unpacked[i].data = i & 0x3F; // Keep within 6 bits just to be clean
    }
    
    encode_deck(unpacked, 52, packed);
    decode_deck(packed, 52, repacked);
    
    for (int i = 0; i < 52; i++) {
        assert(unpacked[i].data == repacked[i].data);
    }
    
    printf("✅ Sequential test passed. 52 distinct elements tightly fitted in 39 bytes.\n");
}

void test_deck_functions() {
    printf("Running Core Deck Methods Test...\n");
    Deck deck;
    init_deck(&deck);
    
    assert(deck.size == 52);
    assert(cards_remaining(&deck) == 52);
    assert(is_empty(&deck) == false);
    
    Card top = peek_card(&deck);
    
    char buf[64];
    card_to_string(top, buf);
    printf("Initial Top card: %s\n", buf);
    // Standard initialization is Clubs, Ace
    assert(strcmp(buf, "Ace of Clubs") == 0);
    
    draw_card(&deck);
    assert(cards_remaining(&deck) == 51);
    
    srand(time(NULL));
    shuffle_deck(&deck);
    
    assert(cards_remaining(&deck) == 51); // didn't resurrect the drawn card
    
    reset_deck(&deck);
    assert(cards_remaining(&deck) == 52);
    
    printf("✅ Deck operations passed.\n");
}

int main() {
    printf("--- libdeck39 test suite ---\n");
    test_sequential_pack_unpack();
    test_deck_functions();
    printf("--- ALL TESTS PASSED ---\n");
    return 0;
}
