# Theory

## Introduction

`libdeck39` is a zero-allocation C99 library designed for compact representation and manipulation of standard playing card decks. The library encodes each card into exactly **6 bits**, enabling a full 52-card deck to be stored in just **39 bytes** — a 25% reduction over naive `uint8_t`-per-card storage.

Every design decision prioritizes predictability: no dynamic memory, no hidden state, and deterministic performance characteristics across all operations.

---

## 6-Bit Encoding Theory

A standard playing card has two properties:

| Property | Values | Bits Required |
|----------|--------|---------------|
| **Suit** | 4 (Clubs, Diamonds, Hearts, Spades) | 2 bits (`00`–`11`) |
| **Rank** | 13 (Ace through King) | 4 bits (`0001`–`1101`) |
| **Total** | — | **6 bits** |

The combined 6-bit value fits within the lower 6 bits of a `uint8_t`:

```
uint8_t layout:  [ 0  0 | S₁ S₀ | R₃ R₂ R₁ R₀ ]
                   ↑       ↑           ↑
                 unused   Suit        Rank
```

### Waste Analysis

In an unpacked representation, each card occupies a full `uint8_t` (8 bits), wasting 2 bits per card — a **25% overhead**. Over 52 cards:

| Mode | Total Bits | Total Bytes |
|------|-----------|-------------|
| Unpacked (1 byte/card) | 416 | 52 |
| Packed (6 bits/card) | 312 | 39 |
| **Savings** | 104 bits | **13 bytes (25%)** |

The packing is achieved by weaving consecutive 6-bit values across byte boundaries. Every group of 4 cards produces exactly 3 bytes (4 × 6 = 24 = 3 × 8), creating a clean periodic structure.

### Joker Representation

Jokers use the sentinel value `0x00` (all 6 bits zero). Since valid cards always have a non-zero Rank (Ace = 1 through King = 13), the value `0x00` is unambiguous. When jokers are enabled, the deck contains 54 cards packed into **41 bytes**.

---

## Library Design Philosophy

### Zero Allocation

The `Deck39_Deck` structure contains a fixed-size array of 54 `Deck39_Card` elements. All memory is caller-managed (stack or static), eliminating:
- `malloc`/`free` lifecycle bugs
- Heap fragmentation
- Hidden allocation failures

### Namespace Isolation

All public symbols use the `deck39_` prefix (functions) or `DECK39_` prefix (types, enums, macros). This prevents symbol collisions when `libdeck39` is linked into larger projects — a critical property for any reusable C library.

### Stack-Based Draw Model

The `top_index` field acts as a stack pointer. Drawing a card increments the index without modifying the underlying array, enabling:
- **O(1) draw** — index increment and return
- **O(1) discard** — index increment (ignoring return value avoids overhead)
- **O(1) reset** — index reset to 0
- **Non-destructive shuffles** — `deck39_shuffle()` only permutes undrawn cards

---

## Libraries and Utilities

| Header | Purpose | Used By |
|--------|---------|---------|
| `<stdint.h>` | Fixed-width types (`uint8_t`, `uint32_t`) for cross-platform consistency | `deck.h`, `deck.c` |
| `<stdbool.h>` | Boolean type for `deck39_is_empty()` and `with_jokers` field | `deck.h`, `deck.c` |
| `<stdlib.h>` | `rand()` for Fisher-Yates shuffle entropy | `deck.c` |
| `<stdio.h>` | `snprintf()` for safe string formatting in `deck39_card_to_string()` | `deck.c` |
| `<assert.h>` | Assertion macros for test harness validation | `tests/test_deck.c` |
| `<time.h>` | `time()` for PRNG seeding via `srand()` | `tests/test_deck.c`, `examples/` |

> **Note:** The public header (`deck.h`) depends only on `<stdint.h>` and `<stdbool.h>`. Implementation headers (`<stdlib.h>`, `<stdio.h>`) are confined to `deck.c` and never leak into consumer code.
