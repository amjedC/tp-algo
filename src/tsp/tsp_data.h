#ifndef TSP_DATA_H
#define TSP_DATA_H

typedef struct {
    int n;          /* number of cities */
    double *x;      /* x coordinates */
    double *y;      /* y coordinates */
    double **dist;  /* distance matrix n x n */
} TSPInstance;

typedef struct {
    int *tour;      /* array of size n+1, tour[n] == tour[0] */
    int n;          /* number of cities */
    double cost;    /* total tour cost */
} TSPTour;

/* Load TSP instance from TSPLIB format file */
TSPInstance *tsp_load(const char *filename);
void tsp_free(TSPInstance *inst);

/* Tour management */
TSPTour *tsp_tour_create(int n);
TSPTour *tsp_tour_copy(const TSPTour *src);
void tsp_tour_free(TSPTour *tour);
double tsp_tour_compute_cost(const TSPTour *tour, const TSPInstance *inst);
void tsp_tour_print(const TSPTour *tour);

#endif
