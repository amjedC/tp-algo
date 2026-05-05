#ifndef KP_LOCAL_H
#define KP_LOCAL_H

#include "kp_data.h"

/* Bit-flip local search: first improvement */
KPSolution *kp_local_first_improvement(const KPSolution *initial, const KPInstance *inst);

/* Bit-flip local search: best improvement */
KPSolution *kp_local_best_improvement(const KPSolution *initial, const KPInstance *inst);

#endif
