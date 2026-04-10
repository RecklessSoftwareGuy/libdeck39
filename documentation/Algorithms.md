# Algorithms

## Fisher-Yates Shuffle — `deck39_shuffle()` / `engine_shuffle()`

**Implementation:** Modern Fisher-Yates (Knuth) in-place shuffle.

### How It Works

Starting from the last undrawn card and iterating backwards, each card is swapped with a uniformly random card from the remaining unvisited range (including itself). This produces an unbiased permutation in a single pass.

```
for i = (remaining - 1) down to 1:
    j = random integer in [0, i]
    swap cards[top_index + i] ↔ cards[top_index + j]
```

Only cards from `top_index` to `size - 1` participate; already-drawn cards are untouched.

The engine's `engine_shuffle()` delegates directly to `deck39_shuffle()` — no duplicate logic.

### Complexity

| Metric | Value | Rationale |
|--------|-------|-----------|
| **Time** | O(N) | Single pass over N undrawn cards |
| **Space** | O(1) | One temporary `Deck39_Card` variable for swaps |

### Why Fisher-Yates?

- **Unbiased**: Every permutation of N elements is equally likely, provided the PRNG is uniform.
- **In-place**: No auxiliary array required — swaps happen within the existing `cards[]` array.
- **Optimal**: O(N) is the theoretical minimum for generating a random permutation.

> **PRNG Advisory:** The library uses `rand()` from `<stdlib.h>`. The application seeds the generator via `srand(time(NULL))` on startup. For cryptographic use cases, replace `rand() % (i + 1)` with a secure alternative (e.g., `arc4random_uniform()` or `/dev/urandom`).

---

## 6-Bit Bitwise Packing — `deck39_encode()` / `deck39_decode()`

**Implementation:** Deterministic big-endian bitwise insertion with modulo-4 periodicity.

### Packing Layout

Every 4 cards (4 × 6 = 24 bits) fill exactly 3 bytes (3 × 8 = 24 bits):

```
Card 0:  [v₅ v₄ v₃ v₂ v₁ v₀]
Card 1:  [v₅ v₄ v₃ v₂ v₁ v₀]
Card 2:  [v₅ v₄ v₃ v₂ v₁ v₀]
Card 3:  [v₅ v₄ v₃ v₂ v₁ v₀]
         ────────────────────────
Byte 0:  [0₅ 0₄ 0₃ 0₂ 0₁ 0₀ 1₅ 1₄]
Byte 1:  [1₃ 1₂ 1₁ 1₀ 2₅ 2₄ 2₃ 2₂]
Byte 2:  [2₁ 2₀ 3₅ 3₄ 3₃ 3₂ 3₁ 3₀]
```

### Shift Operations per Card Position

| Position `i % 4` | Encoding Operations | Decoding Operations |
|:-:|---|---|
| **0** | `byte[n] \|= (v << 2)` | `v = (byte[n] >> 2) & 0x3F` |
| **1** | `byte[n] \|= (v >> 4)`; `byte[n+1] \|= (v << 4)` | `v = (byte[n] & 0x03) << 4 \| (byte[n+1] >> 4)` |
| **2** | `byte[n] \|= (v >> 2)`; `byte[n+1] \|= (v << 6)` | `v = (byte[n] & 0x0F) << 2 \| (byte[n+1] >> 6)` |
| **3** | `byte[n] \|= v` | `v = byte[n] & 0x3F` |

### Complexity

| Metric | Value | Rationale |
|--------|-------|-----------|
| **Time** | O(N) | Single sequential pass; constant work per card |
| **Space** | O(1) | Only integer index trackers |

---

## Engine Persistence — `load_deck()` / `save_deck()`

**Implementation:** Single-pass file I/O with stack-allocated buffers.

### Load Algorithm

```
1. Open file, determine file_size via fseek/ftell
2. packed_size = file_size - 1  (last byte is top_index)
3. Infer deck_size from packed_size:
     39 bytes → 52 cards
     41 bytes → 54 cards
4. Read packed_size bytes into stack buffer[41]
5. Read 1 byte → top_index
6. deck39_decode(buffer, deck_size, deck->cards)
7. Set deck->size, deck->with_jokers, deck->top_index
```

### Save Algorithm

```
1. deck39_encode(deck->cards, deck->size, buffer)
2. fwrite(buffer, packed_size)  — check return
3. fwrite(&top_index, 1)        — check return
```

### Complexity

| Metric | Value | Rationale |
|--------|-------|-----------|
| **Time** | O(N) | One encode/decode pass + file I/O |
| **Space** | O(1) | Stack buffer of 41 bytes max — no heap allocation |

### Why Stack Buffers?

The maximum packed size is 41 bytes (54-card deck). Allocating this on the heap via `malloc`/`calloc` would incur:
- Function call overhead for `malloc` + `free`
- Potential allocation failure that must be handled
- Risk of memory leaks if an error path misses `free`

A stack buffer of `uint8_t buffer[DECK39_PACKED_54]` eliminates all three concerns and aligns with the zero-allocation philosophy.

---

## O(1) Draw/Discard via top_index

### Problem with O(N) Array Shifting

An earlier implementation shifted the entire card array on every draw:

```c
/* OLD — O(N) per draw */
for (uint8_t i = 1; i < deck.size; i++) {
    deck.cards[i - 1] = deck.cards[i];   /* shift all cards left */
}
deck.cards[deck.size - 1] = drawn;        /* push to bottom */
```

For a 52-card deck, this moves 51 bytes per draw — 52 draws to empty the deck costs 52 × 51 = **2,652 byte-copies**.

### Solution: top_index Pointer

The `top_index` field acts as a stack pointer:

```c
/* NEW — O(1) per draw */
card = deck->cards[deck->top_index];
deck->top_index++;
```

Zero byte-copies. The card array remains untouched. Drawing all 52 cards costs exactly **52 index increments**.

| Metric | Old (shift) | New (top_index) |
|--------|-------------|-----------------|
| Draw cost | O(N) | O(1) |
| Memory writes | N-1 copies | 1 increment |
| Full deck draw | N(N-1)/2 copies | N increments |

---

## Complexity Summary

### Core Library

| Function | Time | Space | Notes |
|----------|------|-------|-------|
| `deck39_init()` | O(N) | O(1) | N = 52 or 54 |
| `deck39_shuffle()` | O(N) | O(1) | Fisher-Yates, undrawn only |
| `deck39_draw()` | O(1) | O(1) | top_index++ |
| `deck39_discard()` | O(1) | O(1) | top_index++ (no return) |
| `deck39_peek()` | O(1) | O(1) | Index read |
| `deck39_cards_remaining()` | O(1) | O(1) | size - top_index |
| `deck39_is_empty()` | O(1) | O(1) | top_index >= size |
| `deck39_reset()` | O(1) | O(1) | top_index = 0 |
| `deck39_card_to_string()` | O(1) | O(1) | Table lookup |
| `deck39_encode()` | O(N) | O(1) | Bitwise packing |
| `deck39_decode()` | O(N) | O(1) | Bitwise unpacking |

### Engine Layer

| Function | Time | Space | Notes |
|----------|------|-------|-------|
| `engine_init()` | O(N) | O(1) | init + encode + write |
| `engine_shuffle()` | O(N) | O(1) | read + decode + shuffle + encode + write |
| `engine_draw()` | O(N) | O(1) | Dominated by file I/O + encode/decode |
| `engine_discard()` | O(N) | O(1) | Same as draw |
| `engine_peek()` | O(N) | O(1) | read + decode only (no write) |
| `engine_remaining()` | O(N) | O(1) | read + decode |
| `engine_count()` | O(N) | O(1) | read + decode |
| `engine_reset()` | O(N) | O(1) | read + decode + write |

> **Note:** Engine functions are O(N) due to the encode/decode pass required for file I/O, but the card operations themselves (draw, peek, etc.) are O(1). The I/O cost is unavoidable for persistent storage.
