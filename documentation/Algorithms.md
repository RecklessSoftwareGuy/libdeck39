# Algorithms

## Fisher-Yates Shuffle — `deck39_shuffle()`

**Implementation:** Modern Fisher-Yates (Knuth) in-place shuffle.

### How It Works

Starting from the last undrawn card and iterating backwards, each card is swapped with a uniformly random card from the remaining unvisited range (including itself). This produces an unbiased permutation in a single pass.

```
for i = (remaining - 1) down to 1:
    j = random integer in [0, i]
    swap cards[top_index + i] ↔ cards[top_index + j]
```

Only cards from `top_index` to `size - 1` participate; already-drawn cards are untouched.

### Complexity

| Metric | Value | Rationale |
|--------|-------|-----------|
| **Time** | O(N) | Single pass over N undrawn cards |
| **Space** | O(1) | One temporary `Deck39_Card` variable for swaps |

### Why Fisher-Yates?

- **Unbiased**: Every permutation of N elements is equally likely, provided the PRNG is uniform.
- **In-place**: No auxiliary array required — swaps happen within the existing `cards[]` array.
- **Optimal**: O(N) is the theoretical minimum for generating a random permutation.

> **PRNG Advisory:** The library uses `rand()` from `<stdlib.h>`. Callers **must** seed the generator via `srand()` before the first shuffle. For applications requiring cryptographic randomness, replace the `rand() % (i + 1)` call with a secure alternative (e.g., `arc4random_uniform()` on BSD/macOS, or reading from `/dev/urandom`).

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

The pattern repeats with a strict period of 4, ensuring each card's 6 bits are placed without padding or waste.

### Complexity

| Metric | Value | Rationale |
|--------|-------|-----------|
| **Time** | O(N) | Single sequential pass over N cards; constant work per card |
| **Space** | O(1) | Only integer index trackers used internally |

### Why This Approach?

- **Deterministic**: The modulo-4 pattern maps each card to a fixed bit position with no branching beyond the switch statement.
- **Lossless**: The `& 0x3F` mask during encoding and decoding guarantees that only the 6 significant bits participate — no data corruption.
- **Buffer-aware**: All byte-index advances include bounds checks (`if (byte_idx < total_bytes)`) to prevent out-of-bounds writes when `num_cards` is not a multiple of 4.

---

## Complexity Summary

| Function | Time | Space | Notes |
|----------|------|-------|-------|
| `deck39_init()` | O(N) | O(1) | N = 52 or 54 |
| `deck39_shuffle()` | O(N) | O(1) | Fisher-Yates, undrawn cards only |
| `deck39_draw()` | O(1) | O(1) | Index increment |
| `deck39_discard()` | O(1) | O(1) | Index increment without return |
| `deck39_peek()` | O(1) | O(1) | Index read |
| `deck39_cards_remaining()` | O(1) | O(1) | Arithmetic subtraction |
| `deck39_is_empty()` | O(1) | O(1) | Comparison |
| `deck39_reset()` | O(1) | O(1) | Index reset |
| `deck39_card_to_string()` | O(1) | O(1) | Table lookup + `snprintf` |
| `deck39_encode()` | O(N) | O(1) | Bitwise packing |
| `deck39_decode()` | O(N) | O(1) | Bitwise unpacking |
