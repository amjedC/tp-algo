#include "utils.h"

void rng_init(unsigned int seed) {
    srand(seed);
}

int rand_int(int min, int max) {
    if (min >= max) return min;
    return min + rand() % (max - min + 1);
}

double rand_double(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

double get_time(void) {
    return (double)clock() / CLOCKS_PER_SEC;
}

void shuffle_array(int *arr, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand_int(0, i);
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}

void print_separator(void) {
    printf("============================================================\n");
}
