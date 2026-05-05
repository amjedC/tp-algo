#include "tsp_sa.h"
#include "../common/utils.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Reverse segment tour[start..end] in place */
static void sa_reverse_segment(int *tour, int start, int end) {
    while (start < end) {
        int tmp = tour[start];
        tour[start] = tour[end];
        tour[end] = tmp;
        start++;
        end--;
    }
}

TSPTour *tsp_simulated_annealing(const TSPTour *initial, const TSPInstance *inst,
                                  double T0, double alpha, double T_min) {
    int n = initial->n;
    TSPTour *current = tsp_tour_copy(initial);
    TSPTour *best = tsp_tour_copy(initial);
    double T = T0;
    int iters_per_temp = n; /* more iterations per temperature for larger instances */

    while (T > T_min) {
        for (int iter = 0; iter < iters_per_temp; iter++) {
            /* Pick two random positions (not the endpoints) */
            int i = rand_int(1, n - 2);
            int j = rand_int(1, n - 1);
            if (i == j) continue;
            if (i > j) { int tmp = i; i = j; j = tmp; }

            /* Compute delta for 2-opt move */
            double delta =
                inst->dist[current->tour[i - 1]][current->tour[j]] +
                inst->dist[current->tour[i]][current->tour[j + 1]] -
                inst->dist[current->tour[i - 1]][current->tour[i]] -
                inst->dist[current->tour[j]][current->tour[j + 1]];

            /* Metropolis acceptance criterion */
            if (delta < 0 || rand_double() < exp(-delta / T)) {
                sa_reverse_segment(current->tour, i, j);
                current->cost += delta;

                if (current->cost < best->cost) {
                    memcpy(best->tour, current->tour, (n + 1) * sizeof(int));
                    best->cost = current->cost;
                }
            }
        }

        T *= alpha;
    }

    tsp_tour_free(current);
    return best;
}
