# ─────────────────────────────────────────────────────────────────────
# libdeck39 — Build System
# Produces: static library, shared library, test suite, example binary
# ─────────────────────────────────────────────────────────────────────

CC       = gcc
AR       = ar
CFLAGS   = -Wall -Wextra -Werror -std=c99
LDFLAGS  =

# ── Sources ──────────────────────────────────────────────────────────
LIB_SRC  = app_build/deck.c
LIB_OBJ  = $(LIB_SRC:.c=.o)

# ── Outputs ──────────────────────────────────────────────────────────
STATIC   = libdeck39.a
SHARED   = libdeck39.so
TEST_BIN = tests/test_deck
EX_BIN   = examples/example_usage

# ── Phony targets ────────────────────────────────────────────────────
.PHONY: all lib test example clean

all: lib test example

# ── Library ──────────────────────────────────────────────────────────

lib: $(STATIC) $(SHARED)

$(STATIC): $(LIB_OBJ)
	$(AR) rcs $@ $^

$(SHARED): $(LIB_SRC)
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@

app_build/%.o: app_build/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# ── Test suite ───────────────────────────────────────────────────────

test: $(TEST_BIN)
	@echo ""
	@./$(TEST_BIN)

$(TEST_BIN): tests/test_deck.c $(STATIC)
	$(CC) $(CFLAGS) -Iapp_build $< $(STATIC) -o $@

# ── Example program ─────────────────────────────────────────────────

example: $(EX_BIN)
	@echo ""
	@./$(EX_BIN)

$(EX_BIN): examples/example_usage.c $(STATIC)
	$(CC) $(CFLAGS) -Iapp_build $< $(STATIC) -o $@

# ── Cleanup ──────────────────────────────────────────────────────────

clean:
	rm -f $(LIB_OBJ) $(STATIC) $(SHARED) $(TEST_BIN) $(EX_BIN)
