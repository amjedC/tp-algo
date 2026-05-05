#include <stdio.h>
#include <stdlib.h>
#include "kp_data.h"
#include "kp_greedy.h"
#include "kp_local.h"
#include "kp_sa.h"
#include "kp_genetic.h"
#include "../common/utils.h"

int main(int argc, char *argv[]) {
    const char *filename = "data/s000.kp";
    if (argc > 1) filename = argv[1];

    rng_init((unsigned int)time(NULL));

    printf("Loading Knapsack instance from: %s\n", filename);
    KPInstance *inst = kp_load(filename);
    if (!inst) {
        fprintf(stderr, "Failed to load Knapsack instance.\n");
        return 1;
    }

    double t_start, t_end;
    double times[6];
    int values[6];
    int weights[6];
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
    KPSolution *greedy_det = kp_greedy_deterministic(inst);
    t_end = get_time();
    values[0] = greedy_det->total_value;
    weights[0] = greedy_det->total_weight;
    times[0] = t_end - t_start;
    printf("Value: %d | Weight: %d/%d | Time: %.4f s\n",
           values[0], weights[0], inst->capacity, times[0]);

    /* 2. Greedy Nondeterministic */
    printf("\n--- Running Greedy (Nondeterministic, 20 trials) ---\n");
    t_start = get_time();
    KPSolution *greedy_nondet = kp_greedy_nondeterministic(inst, 20);
    t_end = get_time();
    values[1] = greedy_nondet->total_value;
    weights[1] = greedy_nondet->total_weight;
    times[1] = t_end - t_start;
    printf("Value: %d | Weight: %d/%d | Time: %.4f s\n",
           values[1], weights[1], inst->capacity, times[1]);

    /* 3. Local Search First-Improvement (starting from greedy) */
    printf("\n--- Running Local Search (First-Improvement) ---\n");
    t_start = get_time();
    KPSolution *ls_first = kp_local_first_improvement(greedy_det, inst);
    t_end = get_time();
    values[2] = ls_first->total_value;
    weights[2] = ls_first->total_weight;
    times[2] = t_end - t_start;
    printf("Value: %d | Weight: %d/%d | Time: %.4f s\n",
           values[2], weights[2], inst->capacity, times[2]);

    /* 4. Local Search Best-Improvement (starting from greedy) */
    printf("\n--- Running Local Search (Best-Improvement) ---\n");
    t_start = get_time();
    KPSolution *ls_best = kp_local_best_improvement(greedy_det, inst);
    t_end = get_time();
    values[3] = ls_best->total_value;
    weights[3] = ls_best->total_weight;
    times[3] = t_end - t_start;
    printf("Value: %d | Weight: %d/%d | Time: %.4f s\n",
           values[3], weights[3], inst->capacity, times[3]);

    /* 5. Simulated Annealing (starting from greedy) */
    printf("\n--- Running Simulated Annealing ---\n");
    t_start = get_time();
    KPSolution *sa = kp_simulated_annealing(greedy_det, inst, 1000.0, 0.9995, 0.001);
    t_end = get_time();
    values[4] = sa->total_value;
    weights[4] = sa->total_weight;
    times[4] = t_end - t_start;
    printf("Value: %d | Weight: %d/%d | Time: %.4f s\n",
           values[4], weights[4], inst->capacity, times[4]);

    /* 6. Genetic Algorithm (seeded with greedy) */
    printf("\n--- Running Genetic Algorithm ---\n");
    t_start = get_time();
    KPSolution *ga = kp_genetic(inst, greedy_det, 100, 500, 0.01);
    t_end = get_time();
    values[5] = ga->total_value;
    weights[5] = ga->total_weight;
    times[5] = t_end - t_start;
    printf("Value: %d | Weight: %d/%d | Time: %.4f s\n",
           values[5], weights[5], inst->capacity, times[5]);

    /* Print comparison table */
    printf("\n");
    print_separator();
    printf("     KNAPSACK RESULTS (%s, %d items, cap=%d)\n",
           filename, inst->n, inst->capacity);
    print_separator();
    printf("%-32s | %10s | %10s | %10s\n", "Algorithm", "Value", "Weight", "Time (s)");
    printf("---------------------------------|------------|------------|----------\n");
    for (int i = 0; i < 6; i++) {
        printf("%-32s | %10d | %7d/%d | %8.4f\n",
               names[i], values[i], weights[i], inst->capacity, times[i]);
    }
    print_separator();

    /* Cleanup */
    kp_solution_free(greedy_det);
    kp_solution_free(greedy_nondet);
    kp_solution_free(ls_first);
    kp_solution_free(ls_best);
    kp_solution_free(sa);
    kp_solution_free(ga);
    kp_free(inst);

    return 0;
}
