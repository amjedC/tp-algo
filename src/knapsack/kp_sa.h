#ifndef KP_SA_H
#define KP_SA_H

#include "kp_data.h"

/* Simulated Annealing for 0/1 Knapsack */
KPSolution *kp_simulated_annealing(const KPSolution *initial, const KPInstance *inst,
                                    double T0, double alpha, double T_min);

#endif
