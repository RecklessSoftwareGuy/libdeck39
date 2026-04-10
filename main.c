#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "app_build/engine.h"

// Helper to remove trailing newline
void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void prompt_empty(const char *filename) {
    printf("You have drawn or discarded all cards in the deck.\n");
    printf("Do you want to reshuffle the deck? (y/n): ");
    char buf[16];
    if (fgets(buf, sizeof(buf), stdin)) {
        trim_newline(buf);
        if (strcmp(buf, "y") == 0 || strcmp(buf, "Y") == 0) {
            engine_reset_undrawn(filename);
            engine_shuffle(filename);
            printf("Deck reshuffled.\n");
        } else {
            engine_reset_undrawn(filename);
            printf("Undrawn pointer reset to the top. Deck not reshuffled.\n");
        }
    }
}

void print_card(Deck39_Card card) {
    char buf[DECK39_CARD_STRING_SIZE];
    deck39_card_to_string(card, buf, sizeof(buf));
    printf("%s\n", buf);
}

void run_interactive(const char *filename) {
    char cmd[256];
    printf("Interactive Deck Engine\n");
    printf("Operations: init [jokers], shuffle, peek, draw, discard, quit\n");

    while (1) {
        printf("> ");
        if (!fgets(cmd, sizeof(cmd), stdin)) break;
        trim_newline(cmd);

        if (strcmp(cmd, "quit") == 0 || strcmp(cmd, "exit") == 0) {
            break;
        } else if (strncmp(cmd, "init", 4) == 0) {
            bool use_jokers = false;
            if (strstr(cmd, "jokers") != NULL) {
                use_jokers = true;
            }
            if (engine_init(filename, use_jokers)) {
                printf("Deck initialized and saved to %s (Jokers: %s)\n", filename, use_jokers ? "yes" : "no");
            } else {
                printf("Failed to initialize deck %s\n", filename);
            }
        } else if (strcmp(cmd, "shuffle") == 0) {
            if (engine_shuffle(filename)) {
                printf("Deck shuffled.\n");
            } else {
                printf("Failed to shuffle deck (does file exist?).\n");
            }
        } else if (strcmp(cmd, "peek") == 0) {
            Deck39_Card c = engine_peek(filename);
            if (c.data != 0 || engine_get_undrawn_count(filename) > 0) {
                print_card(c);
            } else {
                printf("Failed to peek (deck empty or not found).\n");
            }
        } else if (strcmp(cmd, "draw") == 0) {
            int undrawn = engine_get_undrawn_count(filename);
            if (undrawn <= 0) {
                if (undrawn == 0) prompt_empty(filename);
                else printf("Deck not found.\n");
                continue;
            }
            Deck39_Card c = engine_draw(filename);
            if (c.data != 0 || undrawn > 0) {
                printf("Drawn: ");
                print_card(c);
                if (undrawn - 1 == 0) {
                    prompt_empty(filename);
                }
            } else {
                printf("Failed to draw.\n");
            }
        } else if (strcmp(cmd, "discard") == 0) {
            int undrawn = engine_get_undrawn_count(filename);
            if (undrawn <= 0) {
                if (undrawn == 0) prompt_empty(filename);
                else printf("Deck not found.\n");
                continue;
            }
            if (engine_discard(filename)) {
                printf("Top card discarded.\n");
                if (undrawn - 1 == 0) {
                    prompt_empty(filename);
                }
            } else {
                printf("Failed to discard.\n");
            }
        } else {
            printf("Unknown command.\n");
        }
    }
}

void print_usage(const char *progname) {
    printf("Usage:\n");
    printf("  Interactive mode: %s <deck_file.cards>\n", progname);
    printf("  CLI mode: %s <operation> <deck_file.cards> [options]\n", progname);
    printf("Operations:\n");
    printf("  init\n  shuffle\n  peek\n  draw\n  discard\n");
}

int main(int argc, char **argv) {
    srand((unsigned int)time(NULL));

    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    if (argc == 2) {
        // Only filename provided, assume interactive loop
        run_interactive(argv[1]);
        return 0;
    }

    const char *operation = argv[1];
    const char *filename = argv[2];

    if (strcmp(operation, "init") == 0) {
        bool jokers = (argc > 3 && strcmp(argv[3], "jokers") == 0);
        if (engine_init(filename, jokers)) {
            printf("Deck initialized\n");
            return 0;
        }
    } else if (strcmp(operation, "shuffle") == 0) {
        if (engine_shuffle(filename)) {
            printf("Deck shuffled\n");
            return 0;
        }
    } else if (strcmp(operation, "peek") == 0) {
        Deck39_Card c = engine_peek(filename);
        int undrawn = engine_get_undrawn_count(filename);
        if (undrawn > 0) {
            print_card(c);
            return 0;
        } else if (undrawn == 0) {
            printf("Deck exhausted.\n");
        }
    } else if (strcmp(operation, "draw") == 0) {
        int undrawn = engine_get_undrawn_count(filename);
        if (undrawn > 0) {
            Deck39_Card c = engine_draw(filename);
            print_card(c);
            if (undrawn - 1 == 0) {
                // If draw is called via arguments rather than interactive, we can't easily prompt.
                // We just output that it was exhausted.
                printf("Warning: Deck exhausted after this draw.\n");
            }
            return 0;
        } else if (undrawn == 0) {
            printf("Error: Deck exhausted.\n");
        }
    } else if (strcmp(operation, "discard") == 0) {
        int undrawn = engine_get_undrawn_count(filename);
        if (undrawn > 0) {
            if (engine_discard(filename)) {
                printf("Card discarded\n");
                if (undrawn - 1 == 0) {
                    printf("Warning: Deck exhausted after this discard.\n");
                }
                return 0;
            }
        } else if (undrawn == 0) {
            printf("Error: Deck exhausted.\n");
        }
    } else {
        print_usage(argv[0]);
    }

    return 1;
}
