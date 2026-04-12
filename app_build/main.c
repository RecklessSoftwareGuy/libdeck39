#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "engine.h"

/**
 * @file main.c
 * @brief CLI and interactive frontend for the deck39 engine.
 *
 * Usage:
 *   Interactive:  deck_engine <deck_file.cards>
 *   CLI:          deck_engine <operation> <deck_file.cards> [options]
 *
 * Operations: init, shuffle, peek, draw, discard, remaining, count, reset
 */

/* ── Helpers ────────────────────────────────────────────────────────── */

static void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

static void print_card(Deck39_Card card) {
    char buf[DECK39_CARD_STRING_SIZE];
    deck39_card_to_string(card, buf, sizeof(buf));
    printf("%s\n", buf);
}

static void prompt_empty(const char *filename) {
    printf("All cards have been drawn or discarded.\n");
    printf("Reshuffle the deck? (y/n): ");

    char buf[16];
    if (fgets(buf, sizeof(buf), stdin)) {
        trim_newline(buf);
        if (strcmp(buf, "y") == 0 || strcmp(buf, "Y") == 0) {
            engine_reset(filename);
            engine_shuffle(filename);
            printf("Deck reshuffled.\n");
        } else {
            engine_reset(filename);
            printf("Draw pointer reset (order preserved).\n");
        }
    }
}

/* ── Interactive Mode ───────────────────────────────────────────────── */

static void run_interactive(const char *filename) {
    char cmd[256];

    printf("Deck Engine — Interactive Mode\n");
    printf("File: %s\n", filename);
    printf("Commands: init [jokers], shuffle, peek, draw, discard,\n");
    printf("          remaining, count, reset, help, quit\n\n");

    while (1) {
        printf("> ");
        if (!fgets(cmd, sizeof(cmd), stdin)) break;
        trim_newline(cmd);

        if (strcmp(cmd, "quit") == 0 || strcmp(cmd, "exit") == 0) {
            break;

        } else if (strcmp(cmd, "help") == 0) {
            printf("  init [jokers]  Create a new deck (52 or 54 cards)\n");
            printf("  shuffle        Shuffle undrawn cards\n");
            printf("  peek           View top card without drawing\n");
            printf("  draw           Draw the top card\n");
            printf("  discard        Discard the top card (silent draw)\n");
            printf("  remaining      Show undrawn card count\n");
            printf("  count          Show total deck size\n");
            printf("  reset          Reset draw pointer to top\n");
            printf("  quit / exit    Exit\n");

        } else if (strncmp(cmd, "init", 4) == 0) {
            bool jokers = (strstr(cmd, "jokers") != NULL);
            if (engine_init(filename, jokers)) {
                printf("Deck initialized (%s). Saved to %s\n",
                       jokers ? "54 cards" : "52 cards", filename);
            } else {
                printf("Error: Failed to initialize deck.\n");
            }

        } else if (strcmp(cmd, "shuffle") == 0) {
            if (engine_shuffle(filename)) {
                printf("Deck shuffled.\n");
            } else {
                printf("Error: Failed to shuffle (does file exist?).\n");
            }

        } else if (strcmp(cmd, "peek") == 0) {
            Deck39_Card c;
            if (engine_peek(filename, &c)) {
                print_card(c);
            } else {
                int rem = engine_remaining(filename);
                if (rem == 0) {
                    prompt_empty(filename);
                } else {
                    printf("Error: Deck file not found.\n");
                }
            }

        } else if (strcmp(cmd, "draw") == 0) {
            Deck39_Card c;
            if (engine_draw(filename, &c)) {
                printf("Drawn: ");
                print_card(c);
                /* Check if that was the last card */
                int rem = engine_remaining(filename);
                if (rem == 0) {
                    prompt_empty(filename);
                }
            } else {
                int rem = engine_remaining(filename);
                if (rem == 0) {
                    prompt_empty(filename);
                } else {
                    printf("Error: Deck file not found.\n");
                }
            }

        } else if (strcmp(cmd, "discard") == 0) {
            if (engine_discard(filename)) {
                printf("Top card discarded.\n");
                int rem = engine_remaining(filename);
                if (rem == 0) {
                    prompt_empty(filename);
                }
            } else {
                int rem = engine_remaining(filename);
                if (rem == 0) {
                    prompt_empty(filename);
                } else {
                    printf("Error: Deck file not found.\n");
                }
            }

        } else if (strcmp(cmd, "remaining") == 0) {
            int rem = engine_remaining(filename);
            if (rem >= 0) {
                printf("%d cards remaining.\n", rem);
            } else {
                printf("Error: Deck file not found.\n");
            }

        } else if (strcmp(cmd, "count") == 0) {
            int total = engine_count(filename);
            if (total >= 0) {
                printf("Deck contains %d total cards.\n", total);
            } else {
                printf("Error: Deck file not found.\n");
            }

        } else if (strcmp(cmd, "reset") == 0) {
            if (engine_reset(filename)) {
                printf("Draw pointer reset to top.\n");
            } else {
                printf("Error: Failed to reset (does file exist?).\n");
            }

        } else {
            printf("Unknown command. Type 'help' for usage.\n");
        }
    }
}

/* ── CLI Mode ───────────────────────────────────────────────────────── */

static void print_usage(const char *progname) {
    printf("Usage:\n");
    printf("  Interactive: %s <deck_file.cards>\n", progname);
    printf("  CLI:         %s <operation> <deck_file.cards> [options]\n\n", progname);
    printf("Operations:\n");
    printf("  init [jokers]  Create a new deck\n");
    printf("  shuffle        Shuffle undrawn cards\n");
    printf("  peek           View top card\n");
    printf("  draw           Draw top card\n");
    printf("  discard        Discard top card\n");
    printf("  remaining      Show undrawn count\n");
    printf("  count          Show total deck size\n");
    printf("  reset          Reset draw pointer\n");
}

int main(int argc, char **argv) {
    srand((unsigned int)time(NULL));

    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    /* Single argument → interactive mode */
    if (argc == 2) {
        run_interactive(argv[1]);
        return 0;
    }

    /* Two+ arguments → CLI mode */
    const char *operation = argv[1];
    const char *filename = argv[2];

    if (strcmp(operation, "init") == 0) {
        bool jokers = (argc > 3 && strcmp(argv[3], "jokers") == 0);
        if (engine_init(filename, jokers)) {
            printf("Deck initialized.\n");
            return 0;
        }
        printf("Error: Failed to initialize.\n");

    } else if (strcmp(operation, "shuffle") == 0) {
        if (engine_shuffle(filename)) {
            printf("Deck shuffled.\n");
            return 0;
        }
        printf("Error: Failed to shuffle.\n");

    } else if (strcmp(operation, "peek") == 0) {
        Deck39_Card c;
        if (engine_peek(filename, &c)) {
            print_card(c);
            return 0;
        }
        int rem = engine_remaining(filename);
        if (rem == 0) printf("Deck exhausted.\n");
        else printf("Error: Deck file not found.\n");

    } else if (strcmp(operation, "draw") == 0) {
        Deck39_Card c;
        if (engine_draw(filename, &c)) {
            print_card(c);
            int rem = engine_remaining(filename);
            if (rem == 0) printf("Warning: Deck exhausted after this draw.\n");
            return 0;
        }
        int rem = engine_remaining(filename);
        if (rem == 0) printf("Error: Deck exhausted.\n");
        else printf("Error: Deck file not found.\n");

    } else if (strcmp(operation, "discard") == 0) {
        if (engine_discard(filename)) {
            printf("Card discarded.\n");
            int rem = engine_remaining(filename);
            if (rem == 0) printf("Warning: Deck exhausted after this discard.\n");
            return 0;
        }
        int rem = engine_remaining(filename);
        if (rem == 0) printf("Error: Deck exhausted.\n");
        else printf("Error: Deck file not found.\n");

    } else if (strcmp(operation, "remaining") == 0) {
        int rem = engine_remaining(filename);
        if (rem >= 0) {
            printf("%d\n", rem);
            return 0;
        }
        printf("Error: Deck file not found.\n");

    } else if (strcmp(operation, "count") == 0) {
        int total = engine_count(filename);
        if (total >= 0) {
            printf("%d\n", total);
            return 0;
        }
        printf("Error: Deck file not found.\n");

    } else if (strcmp(operation, "reset") == 0) {
        if (engine_reset(filename)) {
            printf("Deck reset.\n");
            return 0;
        }
        printf("Error: Failed to reset.\n");

    } else {
        print_usage(argv[0]);
    }

    return 1;
}
