/* Stub: every value is missing until the model is written. */
#include "clt.h"

#include <math.h>

double normal_cdf(double z)
{
    (void)z;
    return NAN;
}

int clt_sample(Rng *r, int kind, long n, int reps, double *z)
{
    (void)r, (void)kind, (void)n, (void)reps, (void)z;
    return -1;
}

double ks_normal(double *x, int n)
{
    (void)x, (void)n;
    return NAN;
}

double clt_distance(int kind, long n)
{
    (void)kind, (void)n;
    return NAN;
}
