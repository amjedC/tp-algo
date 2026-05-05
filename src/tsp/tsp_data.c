#include "tsp_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

TSPInstance *tsp_load(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Error: cannot open file '%s'\n", filename);
        return NULL;
    }

    char line[256];
    int dimension = 0;

    /* Parse header to find DIMENSION and NODE_COORD_SECTION */
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "DIMENSION", 9) == 0) {
            char *p = strchr(line, ':');
            if (p) dimension = atoi(p + 1);
        }
        if (strstr(line, "NODE_COORD_SECTION")) break;
    }

    if (dimension == 0) {
        fprintf(stderr, "Error: could not find DIMENSION in TSP file\n");
        fclose(f);
        return NULL;
    }

    TSPInstance *inst = (TSPInstance *)malloc(sizeof(TSPInstance));
    inst->n = dimension;
    inst->x = (double *)malloc(dimension * sizeof(double));
    inst->y = (double *)malloc(dimension * sizeof(double));

    /* Read coordinates */
    for (int i = 0; i < dimension; i++) {
        int id;
        double cx, cy;
        if (fscanf(f, "%d %lf %lf", &id, &cx, &cy) != 3) {
            fprintf(stderr, "Error: failed to read city %d\n", i);
            free(inst->x);
            free(inst->y);
            free(inst);
            fclose(f);
            return NULL;
        }
        inst->x[i] = cx;
        inst->y[i] = cy;
    }
    fclose(f);

    /* Build Euclidean distance matrix */
    inst->dist = (double **)malloc(dimension * sizeof(double *));
    for (int i = 0; i < dimension; i++) {
        inst->dist[i] = (double *)malloc(dimension * sizeof(double));
        for (int j = 0; j < dimension; j++) {
            double dx = inst->x[i] - inst->x[j];
            double dy = inst->y[i] - inst->y[j];
            inst->dist[i][j] = sqrt(dx * dx + dy * dy);
        }
    }

    printf("Loaded TSP instance: %d cities\n", dimension);
    return inst;
}

void tsp_free(TSPInstance *inst) {
    if (!inst) return;
    free(inst->x);
    free(inst->y);
    for (int i = 0; i < inst->n; i++) free(inst->dist[i]);
    free(inst->dist);
    free(inst);
}

TSPTour *tsp_tour_create(int n) {
    TSPTour *tour = (TSPTour *)malloc(sizeof(TSPTour));
    tour->n = n;
    tour->tour = (int *)malloc((n + 1) * sizeof(int));
    tour->cost = 0.0;
    return tour;
}

TSPTour *tsp_tour_copy(const TSPTour *src) {
    TSPTour *dst = tsp_tour_create(src->n);
    memcpy(dst->tour, src->tour, (src->n + 1) * sizeof(int));
    dst->cost = src->cost;
    return dst;
}

void tsp_tour_free(TSPTour *tour) {
    if (!tour) return;
    free(tour->tour);
    free(tour);
}

double tsp_tour_compute_cost(const TSPTour *tour, const TSPInstance *inst) {
    double cost = 0.0;
    for (int i = 0; i < tour->n; i++) {
        cost += inst->dist[tour->tour[i]][tour->tour[i + 1]];
    }
    return cost;
}

void tsp_tour_print(const TSPTour *tour) {
    printf("Tour: ");
    for (int i = 0; i <= tour->n; i++) {
        printf("%d", tour->tour[i] + 1); /* 1-indexed for display */
        if (i < tour->n) printf(" -> ");
    }
    printf("\nCost: %.2f\n", tour->cost);
}
