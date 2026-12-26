/* Random steps, sample means and the law of large numbers. Theory: docs/theory/01-law-of-large-numbers.md. */
#include "walk.h"

#include <math.h>

void rng_seed(Rng *r, uint64_t seed)
{
    (void)seed;
    for (int i = 0; i < 4; i++) {
        r->s[i] = 0;
    }
}

uint64_t rng_next(Rng *r)
{
    (void)r;
    return 0;
}

double rng_uniform(Rng *r)
{
    (void)r;
    return NAN;
}

double step_draw(Rng *r, int kind)
{
    (void)r;
    (void)kind;
    return NAN;
}

double sample_mean(Rng *r, int kind, long n)
{
    (void)r;
    (void)kind;
    (void)n;
    return NAN;
}

double ks_uniform(Rng *r, long n)
{
    (void)r;
    (void)n;
    return -1;
}

int lln_deviation(Rng *r, int kind, long n, int reps, double mu, double eps, Deviation *out)
{
    (void)r;
    (void)kind;
    (void)n;
    (void)reps;
    (void)mu;
    (void)eps;
    out->msd = out->freq = NAN;
    return -1;
}
