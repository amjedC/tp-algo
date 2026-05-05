#ifndef TSP_SA_H
#define TSP_SA_H

#include "tsp_data.h"

/* Simulated Annealing for TSP using 2-opt perturbation */
TSPTour *tsp_simulated_annealing(const TSPTour *initial, const TSPInstance *inst,
                                  double T0, double alpha, double T_min);

#endif
