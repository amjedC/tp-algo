#include "kp_greedy.h"
#include "../common/utils.h"
#include <stdlib.h>
#include <string.h>

KPSolution *kp_greedy_deterministic(const KPInstance *inst) {
    int n = inst->n;

    /* Create index array sorted by value/weight ratio (descending) */
    int *order = (int *)malloc(n * sizeof(int));
    double *ratio = (double *)malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        order[i] = i;
        ratio[i] = (inst->weight[i] > 0) ?
                   (double)inst->value[i] / inst->weight[i] : 0.0;
    }

    /* Sort by ratio descending (insertion sort) */
    for (int a = 1; a < n; a++) {
        int tmp_o = order[a];
        double tmp_r = ratio[a];
        int b = a - 1;
        while (b >= 0 && ratio[b] < tmp_r) {
            order[b + 1] = order[b];
            ratio[b + 1] = ratio[b];
            b--;
        }
        order[b + 1] = tmp_o;
        ratio[b + 1] = tmp_r;
    }

    /* Greedily pick items */
    KPSolution *sol = kp_solution_create(n);
    int remaining_cap = inst->capacity;

    for (int k = 0; k < n; k++) {
        int i = order[k];
        if (inst->weight[i] <= remaining_cap) {
            sol->selected[i] = 1;
            remaining_cap -= inst->weight[i];
        }
    }

    kp_solution_evaluate(sol, inst);

    free(order);
    free(ratio);
    return sol;
}

KPSolution *kp_greedy_nondeterministic(const KPInstance *inst, int num_trials) {
    int n = inst->n;

    /* Precompute ratios */
    double *ratio = (double *)malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) {
        ratio[i] = (inst->weight[i] > 0) ?
                   (double)inst->value[i] / inst->weight[i] : 0.0;
    }

    KPSolution *best = NULL;

    for (int trial = 0; trial < num_trials; trial++) {
        KPSolution *sol = kp_solution_create(n);
        int remaining_cap = inst->capacity;

        /* Create shuffled index array */
        int *indices = (int *)malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) indices[i] = i;

        /* Process items: higher ratio items have higher probability of being considered first */
        /* Strategy: sort by ratio but with random perturbation */
        double *perturbed = (double *)malloc(n * sizeof(double));
        for (int i = 0; i < n; i++) {
            perturbed[i] = ratio[i] * (0.5 + rand_double());
        }

        /* Sort indices by perturbed ratio (descending) */
        for (int a = 1; a < n; a++) {
            int tmp_i = indices[a];
            double tmp_p = perturbed[a];
            int b = a - 1;
            while (b >= 0 && perturbed[b] < tmp_p) {
                indices[b + 1] = indices[b];
                perturbed[b + 1] = perturbed[b];
                b--;
            }
            indices[b + 1] = tmp_i;
            perturbed[b + 1] = tmp_p;
        }

        /* Greedily pick in perturbed order */
        for (int k = 0; k < n; k++) {
            int i = indices[k];
            if (inst->weight[i] <= remaining_cap) {
                sol->selected[i] = 1;
                remaining_cap -= inst->weight[i];
            }
        }

        kp_solution_evaluate(sol, inst);

        if (!best || sol->total_value > best->total_value) {
            if (best) kp_solution_free(best);
            best = sol;
        } else {
            kp_solution_free(sol);
        }

        free(indices);
        free(perturbed);
    }

    free(ratio);
    return best;
}
