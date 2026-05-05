#ifndef TSP_LOCAL_H
#define TSP_LOCAL_H

#include "tsp_data.h"

/* 2-opt local search: first improvement strategy */
TSPTour *tsp_local_first_improvement(const TSPTour *initial, const TSPInstance *inst);

/* 2-opt local search: best improvement strategy */
TSPTour *tsp_local_best_improvement(const TSPTour *initial, const TSPInstance *inst);

#endif
