# Theory

## Introduction
The `libdeck39` project encapsulates a highly optimized C library for standard card deck management. Adhering to robust system engineering principles, it heavily capitalizes on standard constraints to completely minimize footprint, negating the usage of unpredictable or costly dynamic assignments.

## 6-Bit Encoding Theory
Standard playing card distributions are universally tracked using 2 distinct properties: **Suit** and **Rank**.
With 4 permutations of Suit and 15 meaningful permutations of Rank (1-13 normally, +2 Jokers), we theoretically only require:
- 2 bits for Suit (`00` through `11`)
- 4 bits for Rank (`0001` through `1111`)

Consolidating both values forces the minimum envelope of representation per card down to **6 bits**. In native C, the smallest accessible standalone primitive is `uint8_t` (8 bits). In unpacked deployments, using the native `uint8_t` incurs a 25% waste margin per card ($2/8$ bits completely unused).

By writing the consecutive bytes linearly across `uint8_t` arrays, we can weave 4 cards perfectly into 3 bytes. At a scale of 52 cards, the contiguous sequence of these tightly packed structures spans exactly 39 bytes, preserving precision.

## Libraries and Utilities
- `<stdint.h>`: The project mandates explicit primitive sizes. It relies wholly on `uint8_t`, `uint32_t`, etc., guaranteeing consistent and resilient behavior across diverse machine architectures compared to conventional `int` usage.
- `<stdbool.h>`: Used contextually as a more readable alias for logical truths regarding deck emptiness checks.
- `<assert.h>`: Utilized predominantly in test scripts to rigorously benchmark encode/decode equality logic paths.
- `<time.h>` and `<stdlib.h>`: Standard inclusion for pseudo-random number generation via `rand()` mathematically bounded modulo operations to establish entropy for deck permutations (shuffles).
