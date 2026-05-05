#ifndef TSP_GREEDY_H
#define TSP_GREEDY_H

#include "tsp_data.h"

/* Deterministic greedy: nearest neighbor starting from city 0 */
TSPTour *tsp_greedy_deterministic(const TSPInstance *inst);

/* Nondeterministic greedy: random start + randomized nearest neighbor */
TSPTour *tsp_greedy_nondeterministic(const TSPInstance *inst, int num_trials);

#endif
