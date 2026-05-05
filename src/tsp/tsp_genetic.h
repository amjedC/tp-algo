#ifndef TSP_GENETIC_H
#define TSP_GENETIC_H

#include "tsp_data.h"

/* Genetic Algorithm for TSP */
TSPTour *tsp_genetic(const TSPInstance *inst, const TSPTour *seed,
                     int pop_size, int generations, double mutation_rate);

#endif
