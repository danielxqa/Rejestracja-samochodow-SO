CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
LDFLAGS = -pthread

SRC_DIR = src
BIN_DIR = bin

TARGETS = $(BIN_DIR)/dyrektor \
          $(BIN_DIR)/rejestracja \
          $(BIN_DIR)/urzednik \
          $(BIN_DIR)/petent

.PHONY: all clean dirs

all: dirs $(TARGETS)

dirs:
	mkdir -p $(BIN_DIR) logs

$(BIN_DIR)/dyrektor: $(SRC_DIR)/dyrektor.c $(SRC_DIR)/ipc.c $(SRC_DIR)/logger.c
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/rejestracja: $(SRC_DIR)/rejestracja.c $(SRC_DIR)/ipc.c $(SRC_DIR)/logger.c
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/urzednik: $(SRC_DIR)/urzednik.c $(SRC_DIR)/ipc.c $(SRC_DIR)/logger.c
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/petent: $(SRC_DIR)/petent.c $(SRC_DIR)/ipc.c $(SRC_DIR)/logger.c
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -rf $(BIN_DIR) logs/*.log
