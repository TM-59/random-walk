/* Random steps, sample means and the law of large numbers. Theory: docs/theory/01-law-of-large-numbers.md. */
#include "walk.h"

#include <math.h>
#include <stdlib.h>

static uint64_t splitmix64(uint64_t *x)
{
    uint64_t z = (*x += 0x9e3779b97f4a7c15u);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9u;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebu;
    return z ^ (z >> 31);
}

void rng_seed(Rng *r, uint64_t seed)
{
    for (int i = 0; i < 4; i++) {
        r->s[i] = splitmix64(&seed);
    }
}

static uint64_t rotl(uint64_t x, int k)
{
    return (x << k) | (x >> (64 - k));
}

uint64_t rng_next(Rng *r)
{
    uint64_t *s = r->s;
    uint64_t result = rotl(s[1] * 5, 7) * 9, t = s[1] << 17;
    s[2] ^= s[0];
    s[3] ^= s[1];
    s[1] ^= s[2];
    s[0] ^= s[3];
    s[2] ^= t;
    s[3] = rotl(s[3], 45);
    return result;
}

double rng_uniform(Rng *r)
{
    return (double)(rng_next(r) >> 11) * 0x1.0p-53;
}

double step_draw(Rng *r, int kind)
{
    switch (kind) {
    case STEP_SIGN:
        return (rng_next(r) >> 63) ? 1.0 : -1.0;
    case STEP_UNIFORM:
        return rng_uniform(r);
    case STEP_EXPONENTIAL:
        return -log1p(-rng_uniform(r)); /* inversion: -ln(1 - U), finite since U < 1 */
    default:
        return NAN;
    }
}

double sample_mean(Rng *r, int kind, long n)
{
    if (n < 1) {
        return NAN;
    }
    double sum = 0;
    for (long i = 0; i < n; i++) {
        sum += step_draw(r, kind);
    }
    return sum / n;
}

static int compare(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

double ks_uniform(Rng *r, long n)
{
    if (n < 1) {
        return -1;
    }
    double *u = malloc((size_t)n * sizeof *u);
    if (!u) {
        return -1;
    }
    for (long i = 0; i < n; i++) {
        u[i] = rng_uniform(r);
    }
    qsort(u, (size_t)n, sizeof *u, compare);
    /* F_n jumps from i / n to (i + 1) / n at the (i + 1)-th smallest number. */
    double d = 0;
    for (long i = 0; i < n; i++) {
        d = fmax(d, fmax((double)(i + 1) / n - u[i], u[i] - (double)i / n));
    }
    free(u);
    return d;
}

int lln_deviation(Rng *r, int kind, long n, int reps, double mu, double eps, Deviation *out)
{
    if (n < 1 || reps < 1 || kind < STEP_SIGN || kind > STEP_EXPONENTIAL) {
        return -1;
    }
    double sq = 0;
    long far = 0;
    for (int k = 0; k < reps; k++) {
        double dev = sample_mean(r, kind, n) - mu;
        sq += dev * dev;
        far += fabs(dev) >= eps;
    }
    out->msd = sq / reps;
    out->freq = (double)far / reps;
    return 0;
}
