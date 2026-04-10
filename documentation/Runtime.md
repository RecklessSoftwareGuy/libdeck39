# Runtime Environment and Execution Guide

## Prerequisites

| Requirement | Minimum | Check Command |
|-------------|---------|---------------|
| GCC or Clang | C99 support | `gcc --version` |
| GNU Make | 3.81+ | `make --version` |
| OS | Linux, macOS, or any POSIX-compliant system | — |

---

## Building

All builds use `-Wall -Wextra -Werror -std=c99`.

```bash
make          # Build deck_engine
make test     # Build and run the 12-test suite
make clean    # Remove all build artifacts
```

The build produces a single binary: `deck_engine`.

---

## CLI Mode

Run individual operations as one-shot commands.

### Syntax

```bash
./deck_engine <operation> <deck_file.cards> [options]
```

### Operations

| Command | Example | Description |
|---------|---------|-------------|
| `init` | `./deck_engine init my.cards` | Create a new 52-card deck |
| `init jokers` | `./deck_engine init my.cards jokers` | Create a 54-card deck |
| `shuffle` | `./deck_engine shuffle my.cards` | Shuffle undrawn cards |
| `peek` | `./deck_engine peek my.cards` | View top card |
| `draw` | `./deck_engine draw my.cards` | Draw and display top card |
| `discard` | `./deck_engine discard my.cards` | Discard top card silently |
| `remaining` | `./deck_engine remaining my.cards` | Print undrawn count |
| `count` | `./deck_engine count my.cards` | Print total deck size |
| `reset` | `./deck_engine reset my.cards` | Reset draw pointer to top |

### Example Session

```bash
$ ./deck_engine init game.cards
Deck initialized.

$ ./deck_engine shuffle game.cards
Deck shuffled.

$ ./deck_engine peek game.cards
Queen of Diamonds

$ ./deck_engine draw game.cards
Queen of Diamonds

$ ./deck_engine draw game.cards
Jack of Spades

$ ./deck_engine remaining game.cards
50

$ ./deck_engine count game.cards
52
```

---

## Interactive Mode

Launch with just a filename to enter the REPL:

```bash
./deck_engine my.cards
```

### Available Commands

| Command | Description |
|---------|-------------|
| `init [jokers]` | Create a new deck (52 or 54 cards) |
| `shuffle` | Shuffle undrawn cards |
| `peek` | View top card |
| `draw` | Draw top card |
| `discard` | Discard top card |
| `remaining` | Show undrawn count |
| `count` | Show total deck size |
| `reset` | Reset draw pointer |
| `help` | Show command list |
| `quit` / `exit` | Exit |

### Example Session

```text
Deck Engine — Interactive Mode
File: game.cards
Commands: init [jokers], shuffle, peek, draw, discard,
          remaining, count, reset, help, quit

> init
Deck initialized (52 cards). Saved to game.cards
> shuffle
Deck shuffled.
> draw
Drawn: 10 of Hearts
> draw
Drawn: 3 of Clubs
> remaining
50 cards remaining.
> peek
Ace of Spades
> quit
```

### Empty Deck Behavior

When all cards are drawn or discarded, the engine prompts:

```text
> draw
Drawn: King of Spades
All cards have been drawn or discarded.
Reshuffle the deck? (y/n): y
Deck reshuffled.
> remaining
52 cards remaining.
```

---

## Test Suite

Run with `make test`. The suite contains 12 assertion-based tests covering both the core library and the engine persistence layer.

```text
=== deck_engine Test Suite ===

--- Core Library ---
  [1]  52-card encode/decode round-trip... PASS
  [2]  54-card encode/decode round-trip... PASS
  [3]  Deck lifecycle (init/draw/peek/reset)... PASS
  [4]  Joker initialization (54-card deck)... PASS
  [5]  card_to_string formatting... PASS
  [6]  Full shuffled deck encode/decode integrity... PASS
  [7]  Empty deck edge cases... PASS
  [8]  Discard operation... PASS

--- Engine Persistence ---
  [9]  Engine init/remaining/count... PASS
  [10] Engine peek/draw persistence... PASS
  [11] Engine discard/reset persistence... PASS
  [12] Engine shuffle persistence... PASS

=== ALL 12 TESTS PASSED ===
```

### What Each Test Validates

| Test | Layer | Description |
|------|-------|-------------|
| 1 | Core | 52 sequential values survive encode→decode |
| 2 | Core | 54 values (joker range) survive encode→decode |
| 3 | Core | init, draw, peek, remaining, shuffle, reset work correctly |
| 4 | Core | Joker init produces 54 cards with joker sentinels |
| 5 | Core | card_to_string formats Ace of Spades, King of Hearts, Joker |
| 6 | Core | Shuffled deck survives encode→decode with bit-perfect integrity |
| 7 | Core | Empty deck returns sentinel values, doesn't crash |
| 8 | Core | Discard advances draw pointer without returning card |
| 9 | Engine | init/remaining/count persist correctly across file loads |
| 10 | Engine | peek returns same card as subsequent draw; draw persists state change |
| 11 | Engine | discard reduces remaining; reset restores full count |
| 12 | Engine | shuffle preserves remaining count across file save/load |

---

## Deck File Inspection

Since `.cards` files are binary, use `xxd` to inspect:

```bash
$ xxd my.cards
00000000: 0831 0518 7209 28b3 0d45 24d4 5565 d865  .1..r.(..E$.Ue.e
00000010: a6dc 7618 a392 59a7 a29a abb2 dc72 cf4d  ..v...Y......r.M
00000020: 76df 8e7a efcf 4100                       v..z..A.
```

The last byte (`00`) is the `top_index`, indicating no cards have been drawn.
