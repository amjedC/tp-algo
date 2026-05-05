#include <stdio.h>
#include <stdlib.h>
#include "tsp_data.h"
#include "tsp_greedy.h"
#include "tsp_local.h"
#include "tsp_sa.h"
#include "tsp_genetic.h"
#include "../common/utils.h"

int main(int argc, char *argv[]) {
    const char *filename = "data/a280.tsp";
    if (argc > 1) filename = argv[1];

    rng_init((unsigned int)time(NULL));

    printf("Loading TSP instance from: %s\n", filename);
    TSPInstance *inst = tsp_load(filename);
    if (!inst) {
        fprintf(stderr, "Failed to load TSP instance.\n");
        return 1;
    }

    double t_start, t_end;
    double times[6];
    double costs[6];
    const char *names[6] = {
        "Greedy (Deterministic)",
        "Greedy (Nondeterministic)",
        "Local Search (First-Improv.)",
        "Local Search (Best-Improv.)",
        "Simulated Annealing",
        "Genetic Algorithm"
    };

    /* 1. Greedy Deterministic */
    printf("\n--- Running Greedy (Deterministic) ---\n");
    t_start = get_time();
    TSPTour *greedy_det = tsp_greedy_deterministic(inst);
    t_end = get_time();
    costs[0] = greedy_det->cost;
    times[0] = t_end - t_start;
    printf("Cost: %.2f | Time: %.4f s\n", costs[0], times[0]);

    /* 2. Greedy Nondeterministic */
    printf("\n--- Running Greedy (Nondeterministic, 20 trials) ---\n");
    t_start = get_time();
    TSPTour *greedy_nondet = tsp_greedy_nondeterministic(inst, 20);
    t_end = get_time();
    costs[1] = greedy_nondet->cost;
    times[1] = t_end - t_start;
    printf("Cost: %.2f | Time: %.4f s\n", costs[1], times[1]);

    /* 3. Local Search First-Improvement (starting from greedy) */
    printf("\n--- Running Local Search (First-Improvement) ---\n");
    t_start = get_time();
    TSPTour *ls_first = tsp_local_first_improvement(greedy_det, inst);
    t_end = get_time();
    costs[2] = ls_first->cost;
    times[2] = t_end - t_start;
    printf("Cost: %.2f | Time: %.4f s\n", costs[2], times[2]);

    /* 4. Local Search Best-Improvement (starting from greedy) */
    printf("\n--- Running Local Search (Best-Improvement) ---\n");
    t_start = get_time();
    TSPTour *ls_best = tsp_local_best_improvement(greedy_det, inst);
    t_end = get_time();
    costs[3] = ls_best->cost;
    times[3] = t_end - t_start;
    printf("Cost: %.2f | Time: %.4f s\n", costs[3], times[3]);

    /* 5. Simulated Annealing (starting from greedy) */
    printf("\n--- Running Simulated Annealing ---\n");
    t_start = get_time();
    TSPTour *sa = tsp_simulated_annealing(greedy_det, inst, 10000.0, 0.99, 0.01);
    t_end = get_time();
    costs[4] = sa->cost;
    times[4] = t_end - t_start;
    printf("Cost: %.2f | Time: %.4f s\n", costs[4], times[4]);

    /* 6. Genetic Algorithm (seeded with greedy) */
    printf("\n--- Running Genetic Algorithm ---\n");
    t_start = get_time();
    TSPTour *ga = tsp_genetic(inst, greedy_det, 200, 1000, 0.05);
    t_end = get_time();
    costs[5] = ga->cost;
    times[5] = t_end - t_start;
    printf("Cost: %.2f | Time: %.4f s\n", costs[5], times[5]);

    /* Print comparison table */
    printf("\n");
    print_separator();
    printf("         TSP RESULTS (%s, %d cities)\n", filename, inst->n);
    print_separator();
    printf("%-32s | %10s | %10s\n", "Algorithm", "Best Cost", "Time (s)");
    printf("---------------------------------|------------|----------\n");
    for (int i = 0; i < 6; i++) {
        printf("%-32s | %10.2f | %8.4f\n", names[i], costs[i], times[i]);
    }
    print_separator();

    /* Cleanup */
    tsp_tour_free(greedy_det);
    tsp_tour_free(greedy_nondet);
    tsp_tour_free(ls_first);
    tsp_tour_free(ls_best);
    tsp_tour_free(sa);
    tsp_tour_free(ga);
    tsp_free(inst);

    return 0;
}
