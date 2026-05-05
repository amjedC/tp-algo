#ifndef KP_DATA_H
#define KP_DATA_H

typedef struct {
    int n;          /* number of items */
    int capacity;   /* knapsack capacity */
    int *weight;    /* array of weights */
    int *value;     /* array of values */
} KPInstance;

typedef struct {
    int *selected;      /* binary array: 1 = taken, 0 = not */
    int n;              /* number of items */
    int total_weight;   /* sum of selected weights */
    int total_value;    /* sum of selected values */
} KPSolution;

/* Load knapsack instance from file */
KPInstance *kp_load(const char *filename);
void kp_free(KPInstance *inst);

/* Solution management */
KPSolution *kp_solution_create(int n);
KPSolution *kp_solution_copy(const KPSolution *src);
void kp_solution_free(KPSolution *sol);
void kp_solution_evaluate(KPSolution *sol, const KPInstance *inst);
int kp_solution_is_feasible(const KPSolution *sol, const KPInstance *inst);
void kp_solution_print(const KPSolution *sol, const KPInstance *inst);

#endif
