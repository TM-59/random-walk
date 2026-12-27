/* Stub: every value is missing until the model is written. */
#include "polya.h"

#include <math.h>

int polya_occupation(int dim, int n, double *u)
{
    (void)dim;
    for (int k = 0; k <= n; k++) {
        u[k] = NAN;
    }
    return -1;
}

void polya_first_return(const double *u, int n, double *f)
{
    (void)u;
    for (int k = 0; k <= n; k++) {
        f[k] = NAN;
    }
}

double polya_visits(void)
{
    return NAN;
}

long polya_returns(Rng *r, int dim, int steps, long walks)
{
    (void)r, (void)dim, (void)steps, (void)walks;
    return -1;
}
