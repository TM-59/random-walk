/* Standardised sums and their distance from the normal distribution.
 * Theory: docs/theory/02-central-limit-theorem.md. */
#ifndef CLT_H
#define CLT_H

#include "walk.h"

/* The distribution function of the standard normal law. */
double normal_cdf(double z);

/* Fill z with reps independent copies of (S_n - n mu) / (sigma sqrt(n)), S_n the sum of n steps of
 * the given kind (STEP_SIGN, ...). Returns 0, or -1 when an argument is out of range. */
int clt_sample(Rng *r, int kind, long n, int reps, double *z);

/* The Kolmogorov-Smirnov distance between the n numbers in x and the standard normal law; sorts x.
 * Returns -1 when n < 1 and NAN when x holds a NAN. */
double ks_normal(double *x, int n);

/* sup |P(Z_n <= z) - Phi(z)| of the standardised sum of n steps, from the exact distribution of the
 * sum: binomial for STEP_SIGN, gamma for STEP_EXPONENTIAL. NAN for another kind or n < 1. */
double clt_distance(int kind, long n);

#endif
