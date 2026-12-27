/* The gambler's ruin: a walk between two absorbing ends.
 * Theory: docs/theory/04-gamblers-ruin.md. */
#ifndef RUIN_H
#define RUIN_H

#include "walk.h"

/* What ruin_simulate measures over its games. */
typedef struct {
    double ruined;   /* share of games that end at 0 */
    double steps;    /* mean number of rounds */
    double variance; /* variance of the number of rounds */
} RuinSample;

/* The probability of hitting 0 before n, starting from i, when each round wins 1 with probability
 * p and loses 1 with probability 1 - p; 0 < p < 1, 0 <= i <= n. */
double ruin_probability(double p, int i, int n);

/* The expected number of rounds until 0 or n is hit. */
double ruin_duration(double p, int i, int n);

/* Play games games from i to the end. Returns 0, or -1 when an argument is out of range. */
int ruin_simulate(Rng *r, double p, int i, int n, long games, RuinSample *out);

#endif
