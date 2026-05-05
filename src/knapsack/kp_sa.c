#include "kp_sa.h"
#include "../common/utils.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

KPSolution *kp_simulated_annealing(const KPSolution *initial, const KPInstance *inst,
                                    double T0, double alpha, double T_min) {
    int n = inst->n;
    KPSolution *current = kp_solution_copy(initial);
    KPSolution *best = kp_solution_copy(initial);
    double T = T0;

    while (T > T_min) {
        /* Perturbation: flip a random bit */
        int i = rand_int(0, n - 1);

        int new_weight, new_value;
        if (current->selected[i]) {
            new_weight = current->total_weight - inst->weight[i];
            new_value = current->total_value - inst->value[i];
        } else {
            new_weight = current->total_weight + inst->weight[i];
            new_value = current->total_value + inst->value[i];
        }

        /* If adding makes it infeasible, try removing a random in-item to make room */
        if (new_weight > inst->capacity) {
            /* Skip this move - try a different perturbation */
            /* Instead: remove a random selected item */
            int count_in = 0;
            for (int j = 0; j < n; j++) {
                if (current->selected[j] && j != i) count_in++;
            }
            if (count_in > 0) {
                int target = rand_int(0, count_in - 1);
                int idx = 0;
                for (int j = 0; j < n; j++) {
                    if (current->selected[j] && j != i) {
                        if (idx == target) {
                            /* Remove item j and add item i */
                            new_weight = current->total_weight - inst->weight[j] + inst->weight[i];
                            new_value = current->total_value - inst->value[j] + inst->value[i];
                            if (new_weight <= inst->capacity) {
                                double delta = (double)(current->total_value - new_value);
                                if (delta < 0 || rand_double() < exp(-delta / T)) {
                                    current->selected[j] = 0;
                                    current->selected[i] = 1;
                                    current->total_weight = new_weight;
                                    current->total_value = new_value;
                                    if (current->total_value > best->total_value) {
                                        memcpy(best->selected, current->selected, n * sizeof(int));
                                        best->total_weight = current->total_weight;
                                        best->total_value = current->total_value;
                                    }
                                }
                            }
                            break;
                        }
                        idx++;
                    }
                }
            }
        } else {
            /* Feasible move: apply Metropolis criterion */
            /* We want to maximize value, so delta = old_value - new_value */
            double delta = (double)(current->total_value - new_value);

            if (delta < 0 || rand_double() < exp(-delta / T)) {
                current->selected[i] = 1 - current->selected[i];
                current->total_weight = new_weight;
                current->total_value = new_value;

                if (current->total_value > best->total_value) {
                    memcpy(best->selected, current->selected, n * sizeof(int));
                    best->total_weight = current->total_weight;
                    best->total_value = current->total_value;
                }
            }
        }

        T *= alpha;
    }

    kp_solution_free(current);
    return best;
}
