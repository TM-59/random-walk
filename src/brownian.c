/* Stub: every value is missing until the model is written. */
#include "brownian.h"

#include <math.h>

double normal_draw(Rng *r)
{
    (void)r;
    return NAN;
}

void brownian_path(Rng *r, double t, int n, double *b)
{
    (void)r, (void)t;
    for (int k = 0; k <= n; k++) {
        b[k] = NAN;
    }
}

void brownian_refine(Rng *r, double t, int n, const double *b, double *fine)
{
    (void)r, (void)t, (void)b;
    for (int k = 0; k <= 2 * n; k++) {
        fine[k] = NAN;
    }
}

double quadratic_variation(const double *b, long n)
{
    (void)b, (void)n;
    return NAN;
}

double total_variation(const double *b, long n)
{
    (void)b, (void)n;
    return NAN;
}
