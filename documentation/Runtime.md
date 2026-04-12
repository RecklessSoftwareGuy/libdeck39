# Runtime Environment and Execution Guide

## Prerequisites

| Requirement | Minimum | Check Command |
|-------------|---------|---------------|
| GCC or Clang | C99 support | `gcc --version` |
| GNU Make | 3.81+ | `make --version` |
| OS | Linux, macOS, or any POSIX-compliant system | — |

---

## Building the Library

All builds use the project Makefile with strict compiler flags: `-Wall -Wextra -Werror -std=c99`.

### Build Everything (Library + Tests + Example)
```bash
make
```

### Build Library Only
```bash
make lib
```

This produces two artifacts in the project root:

| File | Type | Description |
|------|------|-------------|
| `libdeck39.a` | Static library | Archive for static linking (`ar rcs`) |
| `libdeck39.so` | Shared library | Position-independent shared object (`-fPIC -shared`) |

### Run Tests
```bash
make test
```

### Run Example
```bash
make example
```

### Clean Build Artifacts
```bash
make clean
```

---

## Integrating libdeck39 Into Your Project

### Static Linking (Recommended)

Copy `libdeck39.a` and `app_build/deck.h` into your project, then compile:

```bash
gcc -std=c99 -I/path/to/deck.h your_program.c /path/to/libdeck39.a -o your_program
```

### Shared Linking

```bash
gcc -std=c99 -I/path/to/deck.h your_program.c -L/path/to/lib -ldeck39 -o your_program
```

At runtime, ensure the library is discoverable:
```bash
export LD_LIBRARY_PATH=/path/to/lib:$LD_LIBRARY_PATH
./your_program
```

---

## Test Suite Output

Running `make test` produces:

```text
=== libdeck39 Test Suite ===

  [1] 52-card encode/decode round-trip... PASS
  [2] 54-card encode/decode round-trip... PASS
  [3] Deck lifecycle (init/draw/peek/reset)... PASS
  [4] Joker initialization (54-card deck)... PASS
  [5] card_to_string formatting... PASS
  [6] Full shuffled deck encode/decode integrity... PASS
  [7] Empty deck edge cases... PASS

=== ALL 7 TESTS PASSED ===
```

### What Each Test Validates

| Test | Description |
|------|-------------|
| 1 | 52 sequential values survive encode→decode round-trip |
| 2 | 54 values (including joker-range) survive encode→decode |
| 3 | `init`, `draw`, `peek`, `remaining`, `shuffle`, `reset` behave correctly |
| 4 | `deck39_init(deck, true)` produces 54 cards with jokers at indices 52–53 |
| 5 | `deck39_card_to_string` outputs correct strings for known cards |
| 6 | A fully shuffled deck survives encode→decode with bit-perfect integrity |
| 7 | Drawing from an empty deck returns sentinel values without crashing |

---

## Example Program Output

Running `make example` produces (card order varies per run):

```text
[+] libdeck39 Example — Encode/Decode Demo
====================================================
[*] Initializing 52-card deck... OK  (size=52)
[*] Shuffling with Fisher-Yates... OK
[*] Encoding 52 cards into 39 bytes... OK
[*] Decoding 39 bytes back to cards... OK
[*] Verifying bit-perfect integrity...
[SUCCESS] 100% bit-perfect recovery.
====================================================
Sample Cards (first 5):
  1. 6 of Spades
  2. 9 of Spades
  3. 9 of Hearts
  4. Jack of Diamonds
  5. King of Spades
====================================================
```

---

## Minimal Integration Example

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deck.h"

int main(void) {
    Deck39_Deck deck;

    /* Initialize with jokers for a 54-card deck */
    deck39_init(&deck, true);

    /* Seed PRNG and shuffle */
    srand((unsigned int)time(NULL));
    deck39_shuffle(&deck);

    /* Draw and print 5 cards */
    for (int i = 0; i < 5; i++) {
        Deck39_Card card = deck39_draw(&deck);
        char buf[DECK39_CARD_STRING_SIZE];
        deck39_card_to_string(card, buf, sizeof(buf));
        printf("Card %d: %s\n", i + 1, buf);
    }

    printf("Remaining: %u\n", deck39_cards_remaining(&deck));
    return 0;
}
```

Compile and run:

```bash
gcc -std=c99 -Iapp_build example.c libdeck39.a -o example
./example
```
