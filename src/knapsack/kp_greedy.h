#ifndef KP_GREEDY_H
#define KP_GREEDY_H

#include "kp_data.h"

/* Deterministic greedy: sort by value/weight ratio, pick greedily */
KPSolution *kp_greedy_deterministic(const KPInstance *inst);

/* Nondeterministic greedy: randomized selection with ratio bias */
KPSolution *kp_greedy_nondeterministic(const KPInstance *inst, int num_trials);

#endif
