#include "tsp_local.h"
#include <stdlib.h>

/* Reverse segment tour[start..end] in place */
static void reverse_segment(int *tour, int start, int end) {
    while (start < end) {
        int tmp = tour[start];
        tour[start] = tour[end];
        tour[end] = tmp;
        start++;
        end--;
    }
}

TSPTour *tsp_local_first_improvement(const TSPTour *initial, const TSPInstance *inst) {
    TSPTour *best = tsp_tour_copy(initial);
    int n = best->n;
    int improved = 1;

    while (improved) {
        improved = 0;
        for (int i = 0; i < n - 1 && !improved; i++) {
            for (int j = i + 2; j < n; j++) {
                /* Skip if edges are adjacent around the cycle */
                if (i == 0 && j == n - 1) continue;

                /* Compute delta for 2-opt move:
                   Remove edges (tour[i], tour[i+1]) and (tour[j], tour[j+1])
                   Add edges (tour[i], tour[j]) and (tour[i+1], tour[j+1]) */
                double delta =
                    inst->dist[best->tour[i]][best->tour[j]] +
                    inst->dist[best->tour[i + 1]][best->tour[j + 1]] -
                    inst->dist[best->tour[i]][best->tour[i + 1]] -
                    inst->dist[best->tour[j]][best->tour[j + 1]];

                if (delta < -1e-10) {
                    /* Apply 2-opt: reverse segment [i+1 .. j] */
                    reverse_segment(best->tour, i + 1, j);
                    best->cost += delta;
                    improved = 1;
                    break; /* first improvement: restart */
                }
            }
        }
    }

    return best;
}

TSPTour *tsp_local_best_improvement(const TSPTour *initial, const TSPInstance *inst) {
    TSPTour *best = tsp_tour_copy(initial);
    int n = best->n;
    int improved = 1;

    while (improved) {
        improved = 0;
        double best_delta = 0.0;
        int best_i = -1, best_j = -1;

        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 2; j < n; j++) {
                if (i == 0 && j == n - 1) continue;

                double delta =
                    inst->dist[best->tour[i]][best->tour[j]] +
                    inst->dist[best->tour[i + 1]][best->tour[j + 1]] -
                    inst->dist[best->tour[i]][best->tour[i + 1]] -
                    inst->dist[best->tour[j]][best->tour[j + 1]];

                if (delta < best_delta - 1e-10) {
                    best_delta = delta;
                    best_i = i;
                    best_j = j;
                }
            }
        }

        if (best_i >= 0) {
            reverse_segment(best->tour, best_i + 1, best_j);
            best->cost += best_delta;
            improved = 1;
        }
    }

    return best;
}
