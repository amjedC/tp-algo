#include "kp_genetic.h"
#include "../common/utils.h"
#include <stdlib.h>
#include <string.h>

/* ----- Internal structures ----- */
typedef struct {
    int *genes;     /* binary array of n */
    int weight;
    int value;
} KPIndividual;

/* ----- Helpers ----- */

static KPIndividual *create_kp_individual(int n) {
    KPIndividual *ind = (KPIndividual *)malloc(sizeof(KPIndividual));
    ind->genes = (int *)calloc(n, sizeof(int));
    ind->weight = 0;
    ind->value = 0;
    return ind;
}

static void free_kp_individual(KPIndividual *ind) {
    if (!ind) return;
    free(ind->genes);
    free(ind);
}

static void evaluate_kp(KPIndividual *ind, int n, const KPInstance *inst) {
    ind->weight = 0;
    ind->value = 0;
    for (int i = 0; i < n; i++) {
        if (ind->genes[i]) {
            ind->weight += inst->weight[i];
            ind->value += inst->value[i];
        }
    }
}

/* Repair: if over capacity, remove items with worst ratio until feasible */
static void repair(KPIndividual *ind, int n, const KPInstance *inst) {
    while (ind->weight > inst->capacity) {
        /* Find selected item with worst ratio */
        int worst = -1;
        double worst_ratio = 1e18;
        for (int i = 0; i < n; i++) {
            if (ind->genes[i]) {
                double r = (inst->weight[i] > 0) ?
                           (double)inst->value[i] / inst->weight[i] : 1e18;
                if (r < worst_ratio) {
                    worst_ratio = r;
                    worst = i;
                }
            }
        }
        if (worst < 0) break;
        ind->genes[worst] = 0;
        ind->weight -= inst->weight[worst];
        ind->value -= inst->value[worst];
    }
}

/* Tournament selection */
static int kp_tournament_select(KPIndividual **pop, int pop_size, int k) {
    int best_idx = rand_int(0, pop_size - 1);
    for (int i = 1; i < k; i++) {
        int idx = rand_int(0, pop_size - 1);
        if (pop[idx]->value > pop[best_idx]->value) {
            best_idx = idx;
        }
    }
    return best_idx;
}

/* Two-point crossover */
static void two_point_crossover(const int *p1, const int *p2, int *child, int n) {
    int pt1 = rand_int(0, n - 2);
    int pt2 = rand_int(pt1 + 1, n - 1);

    for (int i = 0; i < n; i++) {
        if (i >= pt1 && i <= pt2) {
            child[i] = p2[i];
        } else {
            child[i] = p1[i];
        }
    }
}

/* Bit-flip mutation */
static void bitflip_mutate(int *genes, int n, double rate) {
    for (int i = 0; i < n; i++) {
        if (rand_double() < rate) {
            genes[i] = 1 - genes[i];
        }
    }
}

/* ----- Main GA ----- */

KPSolution *kp_genetic(const KPInstance *inst, const KPSolution *seed,
                       int pop_size, int generations, double mutation_rate) {
    int n = inst->n;

    /* Create population */
    KPIndividual **pop = (KPIndividual **)malloc(pop_size * sizeof(KPIndividual *));

    /* First individual is the seed */
    pop[0] = create_kp_individual(n);
    memcpy(pop[0]->genes, seed->selected, n * sizeof(int));
    evaluate_kp(pop[0], n, inst);

    /* Rest are random */
    for (int p = 1; p < pop_size; p++) {
        pop[p] = create_kp_individual(n);
        for (int i = 0; i < n; i++) {
            pop[p]->genes[i] = (rand_double() < 0.5) ? 1 : 0;
        }
        evaluate_kp(pop[p], n, inst);
        repair(pop[p], n, inst);
    }

    /* Track global best */
    int best_idx = 0;
    for (int p = 1; p < pop_size; p++) {
        if (pop[p]->value > pop[best_idx]->value) best_idx = p;
    }
    KPIndividual *global_best = create_kp_individual(n);
    memcpy(global_best->genes, pop[best_idx]->genes, n * sizeof(int));
    global_best->weight = pop[best_idx]->weight;
    global_best->value = pop[best_idx]->value;

    /* Evolution */
    KPIndividual **new_pop = (KPIndividual **)malloc(pop_size * sizeof(KPIndividual *));

    for (int gen = 0; gen < generations; gen++) {
        for (int p = 0; p < pop_size; p++) {
            new_pop[p] = create_kp_individual(n);

            int p1_idx = kp_tournament_select(pop, pop_size, 5);
            int p2_idx = kp_tournament_select(pop, pop_size, 5);

            two_point_crossover(pop[p1_idx]->genes, pop[p2_idx]->genes,
                              new_pop[p]->genes, n);
            bitflip_mutate(new_pop[p]->genes, n, mutation_rate);
            evaluate_kp(new_pop[p], n, inst);
            repair(new_pop[p], n, inst);

            if (new_pop[p]->value > global_best->value) {
                memcpy(global_best->genes, new_pop[p]->genes, n * sizeof(int));
                global_best->weight = new_pop[p]->weight;
                global_best->value = new_pop[p]->value;
            }
        }

        /* Elitism */
        int worst_idx = 0;
        for (int p = 1; p < pop_size; p++) {
            if (new_pop[p]->value < new_pop[worst_idx]->value) worst_idx = p;
        }
        memcpy(new_pop[worst_idx]->genes, global_best->genes, n * sizeof(int));
        new_pop[worst_idx]->weight = global_best->weight;
        new_pop[worst_idx]->value = global_best->value;

        /* Swap populations */
        for (int p = 0; p < pop_size; p++) free_kp_individual(pop[p]);
        KPIndividual **tmp = pop;
        pop = new_pop;
        new_pop = tmp;

        if (gen % 100 == 0) {
            printf("  GA Gen %d: best value = %d\n", gen, global_best->value);
        }
    }

    /* Build result */
    KPSolution *result = kp_solution_create(n);
    memcpy(result->selected, global_best->genes, n * sizeof(int));
    result->total_weight = global_best->weight;
    result->total_value = global_best->value;

    /* Cleanup */
    for (int p = 0; p < pop_size; p++) free_kp_individual(pop[p]);
    free(pop);
    free(new_pop);
    free_kp_individual(global_best);

    return result;
}
