#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

/* Initialize random number generator */
void rng_init(unsigned int seed);

/* Random integer in [min, max] */
int rand_int(int min, int max);

/* Random double in [0, 1) */
double rand_double(void);

/* Get current time in seconds (for benchmarking) */
double get_time(void);

/* Shuffle an integer array using Fisher-Yates */
void shuffle_array(int *arr, int n);

/* Print a separator line */
void print_separator(void);

#endif
