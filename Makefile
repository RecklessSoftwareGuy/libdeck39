# ─────────────────────────────────────────────────────────────────────
# libdeck39 — Build System
# Produces: deck_engine (CLI / Interactive Engine)
# ─────────────────────────────────────────────────────────────────────

CC       = gcc
CFLAGS   = -Wall -Wextra -std=c99
LDFLAGS  =

# ── Sources ──────────────────────────────────────────────────────────
SRC      = app_build/deck.c app_build/engine.c main.c
OBJ      = $(SRC:.c=.o)

# ── Outputs ──────────────────────────────────────────────────────────
ENGINE   = deck_engine

# ── Phony targets ────────────────────────────────────────────────────
.PHONY: all clean

all: $(ENGINE)

# ── Engine ──────────────────────────────────────────────────────────

$(ENGINE): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

app_build/%.o: app_build/%.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

# ── Cleanup ──────────────────────────────────────────────────────────

clean:
	rm -f $(OBJ) $(ENGINE)
