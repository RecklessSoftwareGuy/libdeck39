# deck_engine (libdeck39)

A CLI and interactive deck-of-cards app, powered by an optimized 6-bit encoding engine that stores an entire 52-card deck in just **39 bytes** on disk.

---

## Features

- **Persistent deck files** — deck state is saved to `.cards` files (40 bytes total)
- **Compact encoding** — 52 cards in 39 bytes, 54 cards (with jokers) in 41 bytes
- **O(1) operations** — draw, peek, discard, and reset are all constant-time
- **Dual interface** — interactive REPL or single-shot CLI commands
- **Joker support** — optional 54-card mode with `init jokers`
- **Fisher-Yates shuffle** — unbiased, in-place permutation

---

## Quick Start

### Build

```bash
make          # Build the deck_engine binary
make test     # Build and run the 12-test suite
make clean    # Remove all build artifacts
```

### CLI Usage

```bash
# Create a new deck
./deck_engine init my.cards

# Initialize with jokers (54 cards)
./deck_engine init my.cards jokers

# Shuffle, peek, draw, discard
./deck_engine shuffle my.cards
./deck_engine peek my.cards        # View top card
./deck_engine draw my.cards        # Draw top card
./deck_engine discard my.cards     # Discard top card (silent)

# Query state
./deck_engine remaining my.cards   # Undrawn card count
./deck_engine count my.cards       # Total deck size
./deck_engine reset my.cards       # Reset draw pointer
```

### Interactive Mode

```bash
./deck_engine my.cards
```

Opens a REPL where you type commands directly:

```
Deck Engine — Interactive Mode
File: my.cards
Commands: init [jokers], shuffle, peek, draw, discard,
          remaining, count, reset, help, quit

> init
Deck initialized (52 cards). Saved to my.cards
> shuffle
Deck shuffled.
> draw
Drawn: Queen of Diamonds
> peek
Jack of Spades
> remaining
50 cards remaining.
> quit
```

---

## 6-Bit Card Schema

```
Byte layout:  [ 0  0 | S  S | R  R  R  R ]
                 ↑       ↑         ↑
              unused   Suit      Rank
              (7-6)   (5-4)     (3-0)
```

| Field | Bits | Range | Values |
|-------|------|-------|--------|
| Suit  | 5–4  | 0–3   | 0 = Clubs, 1 = Diamonds, 2 = Hearts, 3 = Spades |
| Rank  | 3–0  | 1–13  | 1 = Ace, 2–10 = Pip, 11 = Jack, 12 = Queen, 13 = King |
| Joker | all  | 0     | `0x00` = Joker sentinel (all 6 bits zero) |

**Packing ratio:** 4 cards × 6 bits = 24 bits = 3 bytes → 52 cards = **39 bytes**.

---

## File Format — `.cards`

Each `.cards` file stores a complete deck state in a minimal binary format:

```
┌─────────────────────────────────┬────────────┐
│  Packed Cards (39 or 41 bytes)  │  top_index │
│  6-bit-per-card encoding        │  (1 byte)  │
└─────────────────────────────────┴────────────┘
```

| Deck Type | Packed Size | + top_index | Total |
|-----------|------------|-------------|-------|
| 52 cards (standard) | 39 bytes | 1 byte | **40 bytes** |
| 54 cards (with jokers) | 41 bytes | 1 byte | **42 bytes** |

The `top_index` byte tracks which card is next to draw. `remaining = deck_size - top_index`.

---

## Architecture

```
┌──────────────────────────────────────────┐
│  main.c — CLI / Interactive Frontend     │
│  Parses commands, renders output         │
└──────────────┬───────────────────────────┘
               │ calls engine_*()
┌──────────────▼───────────────────────────┐
│  engine.c — Persistence Layer            │
│  load_deck() ↔ save_deck()              │
│  Delegates to deck39_* for all logic     │
└──────────────┬───────────────────────────┘
               │ calls deck39_*()
┌──────────────▼───────────────────────────┐
│  deck.c — Core Library                   │
│  Card encoding, shuffle, draw, peek      │
│  Zero-allocation, O(1) operations        │
└──────────────────────────────────────────┘
```

---

## API Reference

### Engine Functions (`engine.h`)

| Function | Returns | Description |
|----------|---------|-------------|
| `engine_init(file, jokers)` | `bool` | Create and save a new deck |
| `engine_shuffle(file)` | `bool` | Shuffle undrawn cards and save |
| `engine_peek(file, &card)` | `bool` | View top card (no file modification) |
| `engine_draw(file, &card)` | `bool` | Draw top card and save |
| `engine_discard(file)` | `bool` | Discard top card and save |
| `engine_remaining(file)` | `int` | Undrawn count (-1 on error) |
| `engine_count(file)` | `int` | Total deck size (-1 on error) |
| `engine_reset(file)` | `bool` | Reset draw pointer and save |

### Core Library Functions (`deck.h`)

| Function | Time | Description |
|----------|------|-------------|
| `deck39_init(deck, jokers)` | O(N) | Initialize 52 or 54 cards |
| `deck39_shuffle(deck)` | O(N) | Fisher-Yates shuffle |
| `deck39_draw(deck)` | O(1) | Draw top card |
| `deck39_discard(deck)` | O(1) | Discard top card |
| `deck39_peek(deck)` | O(1) | View top card |
| `deck39_cards_remaining(deck)` | O(1) | Undrawn count |
| `deck39_is_empty(deck)` | O(1) | Empty check |
| `deck39_reset(deck)` | O(1) | Reset draw pointer |
| `deck39_card_to_string(card, buf, sz)` | O(1) | Card → string |
| `deck39_encode(cards, n, packed)` | O(N) | Pack to 6-bit stream |
| `deck39_decode(packed, n, cards)` | O(N) | Unpack from 6-bit stream |

---

## Project Structure

```
libdeck39/
├── app_build/
│   ├── deck.h          # Core library API header
│   ├── deck.c          # Core library implementation
│   ├── engine.h        # Persistence engine API
│   ├── engine.c        # File I/O persistence layer
│   └── main.c          # CLI / interactive frontend
├── tests/
│   └── test_deck.c     # 12-test assertion suite (core + engine)
├── documentation/
│   ├── Theory.md       # Encoding theory and design rationale
│   ├── Algorithms.md   # Algorithm analysis and complexity
│   └── Runtime.md      # Build, execution, and usage guide
├── Makefile            # Build system
└── README.md           # This file
```

---

## License

See [LICENSE](LICENSE).