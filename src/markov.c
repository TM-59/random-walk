/* Stub: every value is missing until the model is written. */
#include "markov.h"

#include <math.h>

int markov_stationary(const double *p, int n, double *pi)
{
    (void)p;
    for (int i = 0; i < n; i++) {
        pi[i] = NAN;
    }
    return -1;
}

void markov_step(const double *p, int n, const double *mu, double *next)
{
    (void)p, (void)mu;
    for (int i = 0; i < n; i++) {
        next[i] = NAN;
    }
}

double markov_distance(const double *a, const double *b, int n)
{
    (void)a, (void)b, (void)n;
    return NAN;
}

double markov_second_eigenvalue(const double *p, int n, const double *pi)
{
    (void)p, (void)n, (void)pi;
    return NAN;
}

int markov_run(Rng *r, const double *p, int n, int start, long steps, double *time)
{
    (void)r, (void)p, (void)start, (void)steps;
    for (int i = 0; time && i < n; i++) {
        time[i] = NAN;
    }
    return -1;
}
