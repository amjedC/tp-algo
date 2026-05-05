#ifndef KP_GENETIC_H
#define KP_GENETIC_H

#include "kp_data.h"

/* Genetic Algorithm for 0/1 Knapsack */
KPSolution *kp_genetic(const KPInstance *inst, const KPSolution *seed,
                       int pop_size, int generations, double mutation_rate);

#endif
