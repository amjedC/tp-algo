#include "tsp_greedy.h"
#include "../common/utils.h"
#include <float.h>

TSPTour *tsp_greedy_deterministic(const TSPInstance *inst) {
    int n = inst->n;
    TSPTour *tour = tsp_tour_create(n);
    int *visited = (int *)calloc(n, sizeof(int));

    /* Start at city 0 */
    tour->tour[0] = 0;
    visited[0] = 1;

    for (int step = 1; step < n; step++) {
        int current = tour->tour[step - 1];
        int best = -1;
        double best_dist = DBL_MAX;

        /* Find closest unvisited city */
        for (int j = 0; j < n; j++) {
            if (!visited[j] && inst->dist[current][j] < best_dist) {
                best_dist = inst->dist[current][j];
                best = j;
            }
        }

        tour->tour[step] = best;
        visited[best] = 1;
    }

    tour->tour[n] = tour->tour[0]; /* close the tour */
    tour->cost = tsp_tour_compute_cost(tour, inst);

    free(visited);
    return tour;
}

TSPTour *tsp_greedy_nondeterministic(const TSPInstance *inst, int num_trials) {
    int n = inst->n;
    int k = 3; /* consider top-k nearest unvisited */
    if (k > n - 1) k = n - 1;

    TSPTour *best_tour = NULL;

    for (int trial = 0; trial < num_trials; trial++) {
        TSPTour *tour = tsp_tour_create(n);
        int *visited = (int *)calloc(n, sizeof(int));

        /* Random starting city */
        int start = rand_int(0, n - 1);
        tour->tour[0] = start;
        visited[start] = 1;

        for (int step = 1; step < n; step++) {
            int current = tour->tour[step - 1];

            /* Collect all unvisited cities with distances */
            int *candidates = (int *)malloc(n * sizeof(int));
            double *cand_dist = (double *)malloc(n * sizeof(double));
            int num_cand = 0;

            for (int j = 0; j < n; j++) {
                if (!visited[j]) {
                    candidates[num_cand] = j;
                    cand_dist[num_cand] = inst->dist[current][j];
                    num_cand++;
                }
            }

            /* Sort candidates by distance (insertion sort) */
            for (int a = 1; a < num_cand; a++) {
                int tmp_c = candidates[a];
                double tmp_d = cand_dist[a];
                int b = a - 1;
                while (b >= 0 && cand_dist[b] > tmp_d) {
                    candidates[b + 1] = candidates[b];
                    cand_dist[b + 1] = cand_dist[b];
                    b--;
                }
                candidates[b + 1] = tmp_c;
                cand_dist[b + 1] = tmp_d;
            }

            /* Pick randomly from top-k nearest */
            int pick_range = (num_cand < k) ? num_cand : k;
            int pick = rand_int(0, pick_range - 1);
            int next = candidates[pick];

            tour->tour[step] = next;
            visited[next] = 1;

            free(candidates);
            free(cand_dist);
        }

        tour->tour[n] = tour->tour[0];
        tour->cost = tsp_tour_compute_cost(tour, inst);

        /* Keep the best tour */
        if (!best_tour || tour->cost < best_tour->cost) {
            if (best_tour) tsp_tour_free(best_tour);
            best_tour = tour;
        } else {
            tsp_tour_free(tour);
        }

        free(visited);
    }

    return best_tour;
}
