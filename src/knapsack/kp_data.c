#include "kp_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

KPInstance *kp_load(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Error: cannot open file '%s'\n", filename);
        return NULL;
    }

    KPInstance *inst = (KPInstance *)malloc(sizeof(KPInstance));

    if (fscanf(f, "%d", &inst->n) != 1) {
        fprintf(stderr, "Error: failed to read number of items\n");
        free(inst);
        fclose(f);
        return NULL;
    }

    if (fscanf(f, "%d", &inst->capacity) != 1) {
        fprintf(stderr, "Error: failed to read capacity\n");
        free(inst);
        fclose(f);
        return NULL;
    }

    inst->weight = (int *)malloc(inst->n * sizeof(int));
    inst->value = (int *)malloc(inst->n * sizeof(int));

    for (int i = 0; i < inst->n; i++) {
        if (fscanf(f, "%d %d", &inst->weight[i], &inst->value[i]) != 2) {
            fprintf(stderr, "Error: failed to read item %d\n", i);
            free(inst->weight);
            free(inst->value);
            free(inst);
            fclose(f);
            return NULL;
        }
    }

    fclose(f);
    printf("Loaded Knapsack instance: %d items, capacity %d\n", inst->n, inst->capacity);
    return inst;
}

void kp_free(KPInstance *inst) {
    if (!inst) return;
    free(inst->weight);
    free(inst->value);
    free(inst);
}

KPSolution *kp_solution_create(int n) {
    KPSolution *sol = (KPSolution *)malloc(sizeof(KPSolution));
    sol->n = n;
    sol->selected = (int *)calloc(n, sizeof(int));
    sol->total_weight = 0;
    sol->total_value = 0;
    return sol;
}

KPSolution *kp_solution_copy(const KPSolution *src) {
    KPSolution *dst = kp_solution_create(src->n);
    memcpy(dst->selected, src->selected, src->n * sizeof(int));
    dst->total_weight = src->total_weight;
    dst->total_value = src->total_value;
    return dst;
}

void kp_solution_free(KPSolution *sol) {
    if (!sol) return;
    free(sol->selected);
    free(sol);
}

void kp_solution_evaluate(KPSolution *sol, const KPInstance *inst) {
    sol->total_weight = 0;
    sol->total_value = 0;
    for (int i = 0; i < sol->n; i++) {
        if (sol->selected[i]) {
            sol->total_weight += inst->weight[i];
            sol->total_value += inst->value[i];
        }
    }
}

int kp_solution_is_feasible(const KPSolution *sol, const KPInstance *inst) {
    return sol->total_weight <= inst->capacity;
}

void kp_solution_print(const KPSolution *sol, const KPInstance *inst) {
    printf("Selected items: ");
    int count = 0;
    for (int i = 0; i < sol->n; i++) {
        if (sol->selected[i]) {
            printf("%d ", i);
            count++;
        }
    }
    printf("\nItems taken: %d / %d\n", count, sol->n);
    printf("Total weight: %d / %d\n", sol->total_weight, inst->capacity);
    printf("Total value: %d\n", sol->total_value);
}
