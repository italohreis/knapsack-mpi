CC = gcc
MPICC = mpicc
CFLAGS = -O3 -std=c11 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS =

BIN_DIR = bin
BUILD_DIR = build
COMMON_SRC = src/knapsack_common.c
INSTANCE_HEADER = include/knapsack_instance.h

.PHONY: all sequential mpi clean

all: sequential mpi

sequential: $(BIN_DIR)/knapsack_seq

mpi: $(BIN_DIR)/knapsack_mpi

$(BIN_DIR) $(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/knapsack_common.o: $(COMMON_SRC) include/knapsack.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/knapsack_seq: src/knapsack_seq.c $(BUILD_DIR)/knapsack_common.o include/knapsack.h $(INSTANCE_HEADER) | $(BIN_DIR)
	$(CC) $(CFLAGS) src/knapsack_seq.c $(BUILD_DIR)/knapsack_common.o $(LDFLAGS) -o $@

$(BIN_DIR)/knapsack_mpi: src/knapsack_mpi.c $(BUILD_DIR)/knapsack_common.o include/knapsack.h $(INSTANCE_HEADER) | $(BIN_DIR)
	$(MPICC) $(CFLAGS) src/knapsack_mpi.c $(BUILD_DIR)/knapsack_common.o $(LDFLAGS) -o $@

clean:
	rm -rf $(BIN_DIR) $(BUILD_DIR)
