/* Standardised sums and their distance from the normal distribution.
 * Theory: docs/theory/02-central-limit-theorem.md. */
#include "clt.h"

#include <math.h>
#include <stdlib.h>

/* S04 */
double normal_cdf(double z)
{
    return 0.5 * erfc(-z / sqrt(2.0));
}

int clt_sample(Rng *r, int kind, long n, int reps, double *z)
{
    /* mean and variance of the three steps */
    static const double mu[3] = {0, 0.5, 1}, var[3] = {1, 1.0 / 12, 1};
    if (n < 1 || reps < 1 || kind < STEP_SIGN || kind > STEP_EXPONENTIAL) {
        return -1;
    }
    double scale = sqrt(n / var[kind]);
    for (int i = 0; i < reps; i++) {
        z[i] = (sample_mean(r, kind, n) - mu[kind]) * scale;
    }
    return 0;
}

static int compare(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

double ks_normal(double *x, int n)
{
    if (n < 1) {
        return -1;
    }
    qsort(x, (size_t)n, sizeof *x, compare);
    double d = 0;
    for (int i = 0; i < n; i++) {
        double p = normal_cdf(x[i]);
        if (isnan(p)) {
            return NAN;
        }
        d = fmax(d, fmax((i + 1.0) / n - p, p - (double)i / n));
    }
    return d;
}

/* S05: S_n = 2k - n with k binomial; the distance is largest on one side of a jump. */
static double sign_distance(long n)
{
    double below = 0, worst = 0, root = sqrt((double)n);
    for (long k = 0; k <= n; k++) {
        double p = exp(lgamma(n + 1.0) - lgamma(k + 1.0) - lgamma(n - k + 1.0) - n * log(2.0));
        double phi = normal_cdf((2.0 * k - n) / root);
        worst = fmax(worst, fmax(fabs(phi - below), fabs(phi - (below + p))));
        below += p;
    }
    return worst;
}

/* S05: P(S_n <= x) = 1 - exp(-x) sum of x^k / k! over k < n, added up from k = n - 1 down. */
static double gamma_cdf(long n, double x)
{
    if (x <= 0) {
        return 0;
    }
    double term = exp((n - 1) * log(x) - x - lgamma((double)n)), sum = 0;
    for (long k = n - 1; k >= 0; k--) {
        sum += term;
        term *= k / x;
        if (k < x && term < 1e-18 * sum) {
            break;
        }
    }
    return 1 - sum;
}

double clt_distance(int kind, long n)
{
    if (n < 1) {
        return NAN;
    }
    if (kind == STEP_SIGN) {
        return sign_distance(n);
    }
    if (kind != STEP_EXPONENTIAL) {
        return NAN;
    }
    double root = sqrt((double)n), worst = normal_cdf(-root); /* at x = 0, the smallest sum */
    for (int i = -800; i <= 800; i++) {
        double z = 0.01 * i;
        worst = fmax(worst, fabs(gamma_cdf(n, n + z * root) - normal_cdf(z)));
    }
    return worst;
}
