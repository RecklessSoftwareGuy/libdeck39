# ─────────────────────────────────────────────────────────────────────
# deck_engine — Build System
# Produces: deck_engine (CLI/Interactive app), test suite
# ─────────────────────────────────────────────────────────────────────

CC       = gcc
CFLAGS   = -Wall -Wextra -Werror -std=c99

# ── Sources ──────────────────────────────────────────────────────────
LIB_SRC  = app_build/deck.c app_build/engine.c
LIB_OBJ  = $(LIB_SRC:.c=.o)
APP_SRC  = app_build/main.c
APP_OBJ  = $(APP_SRC:.c=.o)

# ── Outputs ──────────────────────────────────────────────────────────
ENGINE   = deck_engine
TEST_BIN = tests/test_deck

# ── Phony targets ────────────────────────────────────────────────────
.PHONY: all test clean

all: $(ENGINE)

# ── Engine binary ────────────────────────────────────────────────────

$(ENGINE): $(LIB_OBJ) $(APP_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

app_build/%.o: app_build/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# ── Test suite ───────────────────────────────────────────────────────

test: $(TEST_BIN)
	@echo ""
	@./$(TEST_BIN)

$(TEST_BIN): tests/test_deck.c $(LIB_OBJ)
	$(CC) $(CFLAGS) -Iapp_build $< $(LIB_OBJ) -o $@

# ── Cleanup ──────────────────────────────────────────────────────────

clean:
	rm -f $(LIB_OBJ) $(APP_OBJ) $(ENGINE) $(TEST_BIN) tests/_test_tmp.cards
