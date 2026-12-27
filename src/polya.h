/* Returns of the simple random walk on the integer lattice in one, two and three dimensions.
 * Theory: docs/theory/03-recurrence.md. */
#ifndef POLYA_H
#define POLYA_H

#include "walk.h"

/* Fill u[0..n] with u[k] = P(the walk in dim dimensions is at the origin at step 2k), dim 1 to 3.
 * Returns 0, or -1 when an argument is out of range. */
int polya_occupation(int dim, int n, double *u);

/* Fill f[0..n] with f[k] = P(the first return happens at step 2k), f[0] = 0, from u[0..n]. */
void polya_first_return(const double *u, int n, double *f);

/* The expected number of visits to the origin (the start included) of the walk in three dimensions,
 * by quadrature of the integral of (exp(-t/3) I0(t/3))^3 over t > 0. */
double polya_visits(void);

/* The number of walks, out of walks started at the origin, that return within steps steps; -1 when
 * an argument is out of range. */
long polya_returns(Rng *r, int dim, int steps, long walks);

#endif
