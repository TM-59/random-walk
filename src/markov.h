/* Finite Markov chains: the stationary distribution and the rate of convergence to it. A chain of n
 * states is an n x n matrix in row order, p[i * n + j] = P(i -> j).
 * Theory: docs/theory/05-markov-chain.md. */
#ifndef MARKOV_H
#define MARKOV_H

#include "walk.h"

enum { MARKOV_MAX = 64 };

/* The distribution pi with pi P = pi, by elimination of one state after the other. Returns 0, or -1
 * when n is out of range (1 to MARKOV_MAX) or the elimination meets a state without a way down. */
int markov_stationary(const double *p, int n, double *pi);

/* next = mu P: the distribution one step later. mu and next must not overlap. */
void markov_step(const double *p, int n, const double *mu, double *next);

/* The total variation distance between two distributions, half the sum of |a - b|. */
double markov_distance(const double *a, const double *b, int n);

/* The modulus of the second eigenvalue of a reversible chain: the factor by which the distance of
 * the chain started in state 0 from pi shrinks per step in the long run. */
double markov_second_eigenvalue(const double *p, int n, const double *pi);

/* Run the chain for steps steps from start and return the last state. When time is not NULL,
 * time[j] receives the share of the steps after which the chain was in state j. */
int markov_run(Rng *r, const double *p, int n, int start, long steps, double *time);

#endif
