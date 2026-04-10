#include "deck.h"
#include <stdlib.h>
#include <stdio.h>

void init_deck(Deck *deck) {
    if (!deck) return;
    deck->size = 52;
    deck->top_index = 0;
    uint8_t index = 0;

    for (int suit = SUIT_CLUBS; suit <= SUIT_SPADES; suit++) {
        for (int rank = RANK_ACE; rank <= RANK_KING; rank++) {
            deck->cards[index].data = ((suit & 0x03) << 4) | (rank & 0x0F);
            index++;
        }
    }
}

void shuffle_deck(Deck *deck) {
    if (!deck || deck->size == 0) return;
    
    uint8_t remaining = deck->size - deck->top_index;
    if (remaining <= 1) return;
    
    for (uint8_t i = remaining - 1; i > 0; i--) {
        uint8_t j = rand() % (i + 1);
        uint8_t actual_i = deck->top_index + i;
        uint8_t actual_j = deck->top_index + j;
        
        Card temp = deck->cards[actual_i];
        deck->cards[actual_i] = deck->cards[actual_j];
        deck->cards[actual_j] = temp;
    }
}

Card draw_card(Deck *deck) {
    Card c = {0};
    if (!deck || is_empty(deck)) return c;
    c = deck->cards[deck->top_index];
    deck->top_index++;
    return c;
}

Card peek_card(const Deck *deck) {
    Card c = {0};
    if (!deck || is_empty(deck)) return c;
    return deck->cards[deck->top_index];
}

uint8_t cards_remaining(const Deck *deck) {
    if (!deck) return 0;
    return deck->size - deck->top_index;
}

bool is_empty(const Deck *deck) {
    if (!deck) return true;
    return deck->top_index >= deck->size;
}

void reset_deck(Deck *deck) {
    if (!deck) return;
    deck->top_index = 0;
}

void card_to_string(Card card, char *buffer) {
    if (!buffer) return;
    uint8_t suit = (card.data >> 4) & 0x03;
    uint8_t rank = card.data & 0x0F;
    
    char const* suit_strs[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
    char const* rank_strs[] = {"None", "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};
    
    if (rank == RANK_BLACK_JOKER) {
        sprintf(buffer, "Black Joker");
    } else if (rank == RANK_RED_JOKER) {
        sprintf(buffer, "Red Joker");
    } else if (rank >= 1 && rank <= 13) {
        sprintf(buffer, "%s of %s", rank_strs[rank], suit_strs[suit]);
    } else {
        sprintf(buffer, "Invalid Card");
    }
}

void encode_deck(const Card *unpacked_cards, uint8_t num_cards, uint8_t *packed_buffer) {
    if (!unpacked_cards || !packed_buffer) return;
    
    uint32_t total_bytes = (num_cards * 6 + 7) / 8;
    for(uint32_t i = 0; i < total_bytes; i++) {
        packed_buffer[i] = 0;
    }
    
    uint32_t byte_index = 0;
    for (uint8_t i = 0; i < num_cards; i++) {
        uint8_t v = unpacked_cards[i].data & 0x3F;
        uint8_t pos = i % 4;
        
        switch(pos) {
            case 0:
                packed_buffer[byte_index] |= (v << 2);
                break;
            case 1:
                packed_buffer[byte_index] |= (v >> 4);
                byte_index++;
                if (byte_index < total_bytes) {
                    packed_buffer[byte_index] |= (v << 4);
                }
                break;
            case 2:
                packed_buffer[byte_index] |= (v >> 2);
                byte_index++;
                if (byte_index < total_bytes) {
                    packed_buffer[byte_index] |= (v << 6);
                }
                break;
            case 3:
                packed_buffer[byte_index] |= v;
                byte_index++;
                break;
        }
    }
}

void decode_deck(const uint8_t *packed_buffer, uint8_t num_cards, Card *unpacked_cards) {
    if (!packed_buffer || !unpacked_cards) return;
    
    uint32_t byte_index = 0;
    for (uint8_t i = 0; i < num_cards; i++) {
        uint8_t pos = i % 4;
        uint8_t v = 0;
        
        switch(pos) {
            case 0:
                v = (packed_buffer[byte_index] >> 2) & 0x3F;
                break;
            case 1:
                v = (packed_buffer[byte_index] & 0x03) << 4;
                byte_index++;
                v |= (packed_buffer[byte_index] >> 4) & 0x0F;
                break;
            case 2:
                v = (packed_buffer[byte_index] & 0x0F) << 2;
                byte_index++;
                v |= (packed_buffer[byte_index] >> 6) & 0x03;
                break;
            case 3:
                v = packed_buffer[byte_index] & 0x3F;
                byte_index++;
                break;
        }
        unpacked_cards[i].data = v;
    }
}
