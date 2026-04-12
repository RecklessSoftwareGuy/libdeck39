# Theory

## Introduction
.0
`deck_engine` is a CLI/interactive application for locally storing and manipulating standard playing card decks. At its core, the engine is powered by `libdeck39` — a zero-allocation C99 library that encodes each card into exactly **6 bits**, enabling a full 52-card deck to be stored in just **39 bytes** on disk.

The application is structured as three layers:
1. **Core library** (`deck.c`) — card encoding, shuffling, drawing
2. **Persistence engine** (`engine.c`) — file I/O wrapper around the core
3. **Frontend** (`main.c`) — CLI and interactive REPL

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

| Mode | Total Bits | Total Bytes |
|------|-----------|-------------|
| Unpacked (1 byte/card) | 416 | 52 |
| Packed (6 bits/card) | 312 | 39 |
| **Savings** | 104 bits | **13 bytes (25%)** |

The packing is achieved by weaving consecutive 6-bit values across byte boundaries. Every 4 cards produce exactly 3 bytes (4 × 6 = 24 = 3 × 8), creating a clean periodic structure.

### Joker Representation

Jokers use the sentinel value `0x00` (all 6 bits zero). Since valid cards always have a non-zero Rank (Ace = 1 through King = 13), the value `0x00` is unambiguous. When jokers are enabled, the deck contains 54 cards packed into **41 bytes**.

---

## Storage Format Theory

### File Layout

Each `.cards` file stores the complete deck state:

```
[packed_cards (39 or 41 bytes)][top_index (1 byte)]
```

- **Packed cards**: the entire 52/54-card deck encoded at 6 bits per card
- **top_index**: a single byte indicating the index of the next card to draw

The deck type (52 vs 54) is inferred from the file size:
- 40 bytes → 52-card deck (39 packed + 1 metadata)
- 42 bytes → 54-card deck (41 packed + 1 metadata)

### Draw Model

The `top_index` byte acts as a stack pointer. Drawing a card simply increments it — the card array is never shifted or modified. This provides:

| Operation | Complexity | Mechanism |
|-----------|-----------|-----------|
| Draw | O(1) | `top_index++`, return `cards[old_top]` |
| Discard | O(1) | `top_index++` (card value ignored) |
| Peek | O(1) | Return `cards[top_index]` |
| Reset | O(1) | `top_index = 0` |

The `remaining` count is computed as `deck_size - top_index`.

### Design Rationale

Storing the entire deck on every save (rather than just the drawn/undrawn boundary) ensures that the `.cards` file is a **complete snapshot** of the deck. This means:
- No separate index files or metadata databases
- A single file copy preserves the entire game state
- The file is self-describing (deck size is computable from file size)

---

## Libraries and Utilities

| Header | Purpose | Used By |
|--------|---------|---------|
| `<stdint.h>` | Fixed-width types (`uint8_t`, `uint32_t`) | `deck.h`, `deck.c`, `engine.c` |
| `<stdbool.h>` | Boolean type | `deck.h`, `engine.h` |
| `<stdlib.h>` | `rand()` for Fisher-Yates shuffle, `srand()` | `deck.c`, `main.c` |
| `<stdio.h>` | `snprintf()`, `fopen`/`fread`/`fwrite` for file I/O | `deck.c`, `engine.c`, `main.c` |
| `<string.h>` | `memset()`, `strcmp()`, `strlen()` | `engine.c`, `main.c` |
| `<time.h>` | `time()` for PRNG seeding | `main.c`, `tests/test_deck.c` |
| `<assert.h>` | Test assertions | `tests/test_deck.c` |

> **Note:** The core library header (`deck.h`) depends only on `<stdint.h>` and `<stdbool.h>`. The engine header (`engine.h`) adds `deck.h`. File I/O headers are confined to the `.c` implementation files.
