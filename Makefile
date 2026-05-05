# Makefile for TP-Algo: TSP and Knapsack optimization algorithms
CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
LDFLAGS = -lm

# Source files
COMMON_SRC = src/common/utils.c

TSP_SRC = src/tsp/tsp_data.c \
          src/tsp/tsp_greedy.c \
          src/tsp/tsp_local.c \
          src/tsp/tsp_sa.c \
          src/tsp/tsp_genetic.c \
          src/tsp/tsp_main.c

KP_SRC = src/knapsack/kp_data.c \
         src/knapsack/kp_greedy.c \
         src/knapsack/kp_local.c \
         src/knapsack/kp_sa.c \
         src/knapsack/kp_genetic.c \
         src/knapsack/kp_main.c

# Include paths
TSP_INC = -Isrc/tsp -Isrc/common
KP_INC = -Isrc/knapsack -Isrc/common

# Targets
all: tsp_solver kp_solver

tsp_solver: $(COMMON_SRC) $(TSP_SRC)
	$(CC) $(CFLAGS) $(TSP_INC) -o tsp_solver $(COMMON_SRC) $(TSP_SRC) $(LDFLAGS)

kp_solver: $(COMMON_SRC) $(KP_SRC)
	$(CC) $(CFLAGS) $(KP_INC) -o kp_solver $(COMMON_SRC) $(KP_SRC) $(LDFLAGS)

clean:
	del /Q tsp_solver.exe kp_solver.exe 2>nul || true

.PHONY: all clean
