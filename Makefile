# === VARIABLES ===
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I include/
AR = ar

# Dossiers
SRC_DIR = src
BUILD_DIR = build
TEST_DIR  = tests

# Fichiers sources et objets
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Cibles
LIB  = $(BUILD_DIR)/libstreamframe.a
TEST = $(BUILD_DIR)/test_runner

# === CIBLES PRINCIPALES ===
.PHONY: all clean test

all: $(LIB)

# === BIBLIOTHÈQUE ===
$(LIB): $(OBJS)
	$(AR) rcs $@ $^

# === COMPILATION DES .c EN .o ===
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# === CRÉATION DU DOSSIER BUILD ===
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# === TESTS ===
test: $(LIB) $(BUILD_DIR)/test_runner
	./$(TEST)

$(BUILD_DIR)/test_runner: $(TEST_DIR)/test_main.c $(LIB) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -lstreamframe -o $@

# === NETTOYAGE ===
clean:
	rm -rf $(BUILD_DIR)
