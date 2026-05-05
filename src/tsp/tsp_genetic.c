#include "tsp_genetic.h"
#include "../common/utils.h"
#include <stdlib.h>
#include <string.h>
#include <float.h>

/* ----- Internal structures ----- */
typedef struct {
    int *tour;      /* permutation of cities (size n+1, last = first) */
    double fitness;
} Individual;

/* ----- Helpers ----- */

static Individual *create_individual(int n) {
    Individual *ind = (Individual *)malloc(sizeof(Individual));
    ind->tour = (int *)malloc((n + 1) * sizeof(int));
    ind->fitness = DBL_MAX;
    return ind;
}

static void free_individual(Individual *ind) {
    if (!ind) return;
    free(ind->tour);
    free(ind);
}

static double evaluate(Individual *ind, int n, const TSPInstance *inst) {
    double cost = 0.0;
    for (int i = 0; i < n; i++) {
        cost += inst->dist[ind->tour[i]][ind->tour[i + 1]];
    }
    ind->fitness = cost;
    return cost;
}

/* Tournament selection: pick k random individuals, return index of best */
static int tournament_select(Individual **pop, int pop_size, int k) {
    int best_idx = rand_int(0, pop_size - 1);
    for (int i = 1; i < k; i++) {
        int idx = rand_int(0, pop_size - 1);
        if (pop[idx]->fitness < pop[best_idx]->fitness) {
            best_idx = idx;
        }
    }
    return best_idx;
}

/* Order Crossover (OX)
   All tours assumed to start with city 0 at position 0.
   We work on positions 1..n-1 which contain a permutation of cities 1..n-1. */
static void order_crossover(const int *p1, const int *p2, int *child, int n) {
    int len = n - 1; /* positions 1..n-1, so len = n-1 elements */
    if (len < 2) {
        memcpy(child, p1, (n + 1) * sizeof(int));
        return;
    }

    int start = rand_int(0, len - 2);
    int end = rand_int(start + 1, len - 1);
    /* start and end are indices into positions 1..n-1 (0-based within that range) */

    int *used = (int *)calloc(n, sizeof(int));
    used[0] = 1; /* city 0 is always at position 0 */

    /* Initialize all internal positions to -1 */
    child[0] = 0;
    child[n] = 0;
    for (int i = 1; i < n; i++) child[i] = -1;

    /* Copy segment from p1: positions (start+1) to (end+1) */
    for (int i = start; i <= end; i++) {
        child[i + 1] = p1[i + 1];
        used[p1[i + 1]] = 1;
    }

    /* Fill remaining from p2 in order, wrapping around */
    int fill = (end + 1) % len; /* index into 0..len-1 range */
    for (int i = 0; i < len; i++) {
        int src = ((end + 1 + i) % len); /* source index in 0..len-1 */
        int gene = p2[src + 1]; /* +1 to convert to tour position */
        if (!used[gene]) {
            /* Skip positions that are already filled (the copied segment) */
            while (child[fill + 1] != -1) {
                fill = (fill + 1) % len;
            }
            child[fill + 1] = gene;
            used[gene] = 1;
            fill = (fill + 1) % len;
        }
    }

    free(used);
}

/* Swap mutation */
static void swap_mutate(int *tour, int n, double rate) {
    for (int i = 1; i < n; i++) {
        if (rand_double() < rate) {
            int j = rand_int(1, n - 1);
            int tmp = tour[i];
            tour[i] = tour[j];
            tour[j] = tmp;
        }
    }
    tour[n] = tour[0]; /* keep tour closed */
}

/* Inversion mutation (reverse a random sub-segment) */
static void inversion_mutate(int *tour, int n) {
    int i = rand_int(1, n - 2);
    int j = rand_int(i + 1, n - 1);
    while (i < j) {
        int tmp = tour[i];
        tour[i] = tour[j];
        tour[j] = tmp;
        i++; j--;
    }
    tour[n] = tour[0];
}

/* ----- Main GA ----- */

TSPTour *tsp_genetic(const TSPInstance *inst, const TSPTour *seed,
                     int pop_size, int generations, double mutation_rate) {
    int n = inst->n;

    /* Create population */
    Individual **pop = (Individual **)malloc(pop_size * sizeof(Individual *));

    /* First individual is the seed (greedy solution) */
    pop[0] = create_individual(n);
    memcpy(pop[0]->tour, seed->tour, (n + 1) * sizeof(int));
    evaluate(pop[0], n, inst);

    /* Initialize rest with nearest-neighbor from random start cities,
       then rotate so city 0 is at position 0 */
    for (int p = 1; p < pop_size; p++) {
        pop[p] = create_individual(n);
        int *visited = (int *)calloc(n, sizeof(int));
        int start = rand_int(0, n - 1);

        int *raw = (int *)malloc(n * sizeof(int));
        raw[0] = start;
        visited[start] = 1;

        for (int step = 1; step < n; step++) {
            int cur = raw[step - 1];
            int best1 = -1, best2 = -1, best3 = -1;
            double d1 = DBL_MAX, d2 = DBL_MAX, d3 = DBL_MAX;
            for (int j = 0; j < n; j++) {
                if (visited[j]) continue;
                double d = inst->dist[cur][j];
                if (d < d1) { d3 = d2; best3 = best2; d2 = d1; best2 = best1; d1 = d; best1 = j; }
                else if (d < d2) { d3 = d2; best3 = best2; d2 = d; best2 = j; }
                else if (d < d3) { d3 = d; best3 = j; }
            }
            int pick;
            double r = rand_double();
            if (best3 >= 0 && r < 0.1) pick = best3;
            else if (best2 >= 0 && r < 0.3) pick = best2;
            else pick = best1;
            raw[step] = pick;
            visited[pick] = 1;
        }

        /* Rotate so city 0 is at position 0 */
        int zero_pos = 0;
        for (int i = 0; i < n; i++) {
            if (raw[i] == 0) { zero_pos = i; break; }
        }
        for (int i = 0; i < n; i++) {
            pop[p]->tour[i] = raw[(zero_pos + i) % n];
        }
        pop[p]->tour[n] = 0;

        evaluate(pop[p], n, inst);
        free(visited);
        free(raw);
    }

    /* Track global best */
    int best_idx = 0;
    for (int p = 1; p < pop_size; p++) {
        if (pop[p]->fitness < pop[best_idx]->fitness) best_idx = p;
    }
    Individual *global_best = create_individual(n);
    memcpy(global_best->tour, pop[best_idx]->tour, (n + 1) * sizeof(int));
    global_best->fitness = pop[best_idx]->fitness;

    printf("  GA initial best = %.2f (pop size %d)\n", global_best->fitness, pop_size);

    /* Evolution loop */
    Individual **new_pop = (Individual **)malloc(pop_size * sizeof(Individual *));

    for (int gen = 0; gen < generations; gen++) {
        for (int p = 0; p < pop_size; p++) {
            new_pop[p] = create_individual(n);

            int p1_idx = tournament_select(pop, pop_size, 5);
            int p2_idx = tournament_select(pop, pop_size, 5);

            order_crossover(pop[p1_idx]->tour, pop[p2_idx]->tour,
                          new_pop[p]->tour, n);

            /* Apply mutation */
            if (rand_double() < mutation_rate) {
                swap_mutate(new_pop[p]->tour, n, 0.02);
            }
            if (rand_double() < mutation_rate) {
                inversion_mutate(new_pop[p]->tour, n);
            }

            evaluate(new_pop[p], n, inst);

            if (new_pop[p]->fitness < global_best->fitness) {
                memcpy(global_best->tour, new_pop[p]->tour, (n + 1) * sizeof(int));
                global_best->fitness = new_pop[p]->fitness;
            }
        }

        /* Elitism: replace worst in new_pop with global_best */
        int worst_idx = 0;
        for (int p = 1; p < pop_size; p++) {
            if (new_pop[p]->fitness > new_pop[worst_idx]->fitness) worst_idx = p;
        }
        memcpy(new_pop[worst_idx]->tour, global_best->tour, (n + 1) * sizeof(int));
        new_pop[worst_idx]->fitness = global_best->fitness;

        /* Swap populations */
        for (int p = 0; p < pop_size; p++) free_individual(pop[p]);
        Individual **tmp = pop;
        pop = new_pop;
        new_pop = tmp;

        if (gen % 100 == 0) {
            printf("  GA Gen %d: best = %.2f\n", gen, global_best->fitness);
        }
    }

    /* Build result tour */
    TSPTour *result = tsp_tour_create(n);
    memcpy(result->tour, global_best->tour, (n + 1) * sizeof(int));
    result->cost = global_best->fitness;

    /* Cleanup */
    for (int p = 0; p < pop_size; p++) free_individual(pop[p]);
    free(pop);
    free(new_pop);
    free_individual(global_best);

    return result;
}
