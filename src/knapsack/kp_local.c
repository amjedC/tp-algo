#include "kp_local.h"
#include <stdlib.h>
#include <string.h>

KPSolution *kp_local_first_improvement(const KPSolution *initial, const KPInstance *inst) {
    KPSolution *best = kp_solution_copy(initial);
    int n = inst->n;
    int improved = 1;

    while (improved) {
        improved = 0;

        /* Try flipping each bit */
        for (int i = 0; i < n; i++) {
            int delta_value, delta_weight;

            if (best->selected[i]) {
                /* Try removing item i */
                delta_value = -inst->value[i];
                delta_weight = -inst->weight[i];
            } else {
                /* Try adding item i */
                delta_value = inst->value[i];
                delta_weight = inst->weight[i];
            }

            int new_weight = best->total_weight + delta_weight;
            int new_value = best->total_value + delta_value;

            /* Accept if feasible and improves value */
            if (new_weight <= inst->capacity && new_value > best->total_value) {
                best->selected[i] = 1 - best->selected[i];
                best->total_weight = new_weight;
                best->total_value = new_value;
                improved = 1;
                break; /* first improvement: restart */
            }
        }

        /* Also try swap moves: swap one in-item with one out-item */
        if (!improved) {
            for (int i = 0; i < n && !improved; i++) {
                if (!best->selected[i]) continue; /* i must be in */
                for (int j = 0; j < n; j++) {
                    if (best->selected[j]) continue; /* j must be out */
                    if (i == j) continue;

                    int new_weight = best->total_weight - inst->weight[i] + inst->weight[j];
                    int new_value = best->total_value - inst->value[i] + inst->value[j];

                    if (new_weight <= inst->capacity && new_value > best->total_value) {
                        best->selected[i] = 0;
                        best->selected[j] = 1;
                        best->total_weight = new_weight;
                        best->total_value = new_value;
                        improved = 1;
                        break;
                    }
                }
            }
        }
    }

    return best;
}

KPSolution *kp_local_best_improvement(const KPSolution *initial, const KPInstance *inst) {
    KPSolution *best = kp_solution_copy(initial);
    int n = inst->n;
    int improved = 1;

    while (improved) {
        improved = 0;
        int best_delta_value = 0;
        int best_move_type = 0; /* 0=none, 1=flip, 2=swap */
        int best_i = -1, best_j = -1;

        /* Try all single bit-flips */
        for (int i = 0; i < n; i++) {
            int delta_value, delta_weight;

            if (best->selected[i]) {
                delta_value = -inst->value[i];
                delta_weight = -inst->weight[i];
            } else {
                delta_value = inst->value[i];
                delta_weight = inst->weight[i];
            }

            int new_weight = best->total_weight + delta_weight;

            if (new_weight <= inst->capacity && delta_value > best_delta_value) {
                best_delta_value = delta_value;
                best_move_type = 1;
                best_i = i;
            }
        }

        /* Try all swap moves */
        for (int i = 0; i < n; i++) {
            if (!best->selected[i]) continue;
            for (int j = 0; j < n; j++) {
                if (best->selected[j]) continue;
                if (i == j) continue;

                int new_weight = best->total_weight - inst->weight[i] + inst->weight[j];
                int delta_value = -inst->value[i] + inst->value[j];

                if (new_weight <= inst->capacity && delta_value > best_delta_value) {
                    best_delta_value = delta_value;
                    best_move_type = 2;
                    best_i = i;
                    best_j = j;
                }
            }
        }

        /* Apply best move */
        if (best_move_type == 1) {
            best->selected[best_i] = 1 - best->selected[best_i];
            kp_solution_evaluate(best, inst);
            improved = 1;
        } else if (best_move_type == 2) {
            best->selected[best_i] = 0;
            best->selected[best_j] = 1;
            kp_solution_evaluate(best, inst);
            improved = 1;
        }
    }

    return best;
}
