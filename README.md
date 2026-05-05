# TP Algorithmes d'Optimisation — TSP & Knapsack


Name: Chikha Amjed  
Level: 1 Master >> G1


### Algorithmes implémentés

| # | Algorithme | Description |
|---|-----------|-------------|
| 1 | **Greedy (Déterministe)** | TSP: plus proche voisin. KP: ratio valeur/poids |
| 2 | **Greedy (Non-déterministe)** | Choix randomisé parmi les meilleurs candidats |
| 3 | **Recherche Locale (First-Improvement)** | TSP: 2-opt. KP: bit-flip + swap |
| 4 | **Recherche Locale (Best-Improvement)** | Parcourt tout le voisinage, prend le meilleur |
| 5 | **Recuit Simulé (SA)** | Perturbation + critère de Metropolis |
| 6 | **Algorithme Génétique (GA)** | TSP: OX crossover. KP: crossover 2-points |

## Structure du projet

```
tp-algo/
├── data/
│   ├── a280.tsp          # Instance TSP (280 villes, format TSPLIB)
│   └── s000.kp           # Instance Knapsack (50 objets)
├── src/
│   ├── common/            # Utilitaires (RNG, timer)
│   ├── tsp/               # Algorithmes TSP
│   └── knapsack/          # Algorithmes Knapsack
├── Makefile
└── README.md
```

## Compilation

### Avec GCC (MinGW sur Windows)


# Compiler le solveur TSP
gcc -Wall -O2 -std=c99 -Isrc/tsp -Isrc/common -o tsp_solver.exe src/common/utils.c src/tsp/tsp_data.c src/tsp/tsp_greedy.c src/tsp/tsp_local.c src/tsp/tsp_sa.c src/tsp/tsp_genetic.c src/tsp/tsp_main.c -lm

# Compiler le solveur Knapsack
gcc -Wall -O2 -std=c99 -Isrc/knapsack -Isrc/common -o kp_solver.exe src/common/utils.c src/knapsack/kp_data.c src/knapsack/kp_greedy.c src/knapsack/kp_local.c src/knapsack/kp_sa.c src/knapsack/kp_genetic.c src/knapsack/kp_main.c -lm


## Exécution


# TSP (par défaut: data/a280.tsp)
./tsp_solver.exe
./tsp_solver.exe data/a280.tsp    

# Knapsack (par défaut: data/s000.kp)
./kp_solver.exe
./kp_solver.exe data/s000.kp      


## Résultats attendus

### TSP (a280, 280 villes)


Algorithm                        |  Best Cost |   Time (s)
---------------------------------|------------|----------
Greedy (Deterministic)           |    3148.11 |   0.0000
Greedy (Nondeterministic)        |    ~5000   |   0.0200
Local Search (First-Improv.)     |    2803.26 |   0.0010
Local Search (Best-Improv.)      |    2726.21 |   0.0020
Simulated Annealing              |    ~2880   |   0.0170
Genetic Algorithm                |    ~2970   |   0.3300


### Knapsack (50 objets, capacité 14239)


Algorithm                        |      Value |     Weight
---------------------------------|------------|------------
Greedy (Deterministic)           |      14708 |   14222/14239
Greedy (Nondeterministic)        |      ~14300|   variable
Local Search (First-Improv.)     |      14708 |   14222/14239
Local Search (Best-Improv.)      |      14708 |   14222/14239
Simulated Annealing              |      14708 |   14222/14239
Genetic Algorithm                |      14714 |   14232/14239

