/* The law of large numbers against theory: docs/theory/01-law-of-large-numbers.md (S01-S03). The
 * means, variances, kurtoses and bands are written out here again, independently of src/walk.c, so a
 * wrong formula there cannot pass. */
#include "../src/walk.h"
#include "check.h"

#include <math.h>

enum { REPS = 2000 };

/* Mean, variance and kurtosis of the three steps. */
static const double MU[3] = {0.0, 0.5, 1.0};
static const double VAR[3] = {1.0, 1.0 / 12, 1.0};
static const double KURT[3] = {1.0, 9.0 / 5, 9.0};
static const long NS[4] = {10, 100, 1000, 10000};

/* S01: the mean and variance of a million uniform numbers. */
static void test_uniform_moments(void)
{
    Rng r;
    rng_seed(&r, 1);
    const long n = 1000000;
    double sum = 0, sq = 0;
    int inside = 1;
    for (long i = 0; i < n; i++) {
        double u = rng_uniform(&r);
        inside &= u >= 0 && u < 1;
        sum += u;
        sq += u * u;
    }
    double mean = sum / n, var = sq / n - mean * mean;
    CHECK(inside);
    CHECK_LE(fabs(mean - 0.5), 4 * sqrt(1.0 / 12 / n));
    CHECK_REL(var, 1.0 / 12, 4 * sqrt((9.0 / 5 - 1) / n));
}

/* S01: sqrt(n) D_n below the 1 % point of Kolmogorov's law. */
static void test_kolmogorov_smirnov_distance(void)
{
    const long n = 100000;
    for (uint64_t seed = 1; seed <= 3; seed++) {
        Rng r;
        rng_seed(&r, seed);
        double d = ks_uniform(&r, n);
        CHECK(d >= 0);
        double ks = d >= 0 ? sqrt((double)n) * d : INFINITY; /* -1 is the error return */
        CHECK_LE(ks, 1.628);
    }
}

/* n D_n / sigma^2 for one step kind and n, from REPS replications. */
static double scaled_deviation(int kind, long n, uint64_t seed)
{
    Rng r;
    Deviation d = {NAN, NAN};
    rng_seed(&r, seed);
    if (lln_deviation(&r, kind, n, REPS, MU[kind], 1.0, &d) != 0) {
        return NAN;
    }
    return n * d.msd / VAR[kind];
}

/* S02: n D_n / sigma^2 lies within 1 +- 4 sqrt((kappa_n - 1) / R). */
static void test_deviation_shrinks_like_one_over_root_n(void)
{
    for (int kind = 0; kind < 3; kind++) {
        for (int i = 0; i < 4; i++) {
            double kappa_n = 3 + (KURT[kind] - 3) / NS[i];
            CHECK_REL(scaled_deviation(kind, NS[i], 100 + 10 * kind + i), 1.0,
                      4 * sqrt((kappa_n - 1) / REPS));
        }
    }
}

/* S02: the least-squares slope of log10 sqrt(D_n) against log10 n is -1/2. */
static void test_deviation_slope_is_minus_one_half(void)
{
    for (int kind = 0; kind < 3; kind++) {
        double sx = 0, sy = 0, sxx = 0, sxy = 0;
        for (int i = 0; i < 4; i++) {
            double x = log10((double)NS[i]);
            double y = 0.5 * log10(scaled_deviation(kind, NS[i], 200 + 10 * kind + i) * VAR[kind] / NS[i]);
            sx += x;
            sy += y;
            sxx += x * x;
            sxy += x * y;
        }
        double slope = (4 * sxy - sx * sy) / (4 * sxx - sx * sx);
        CHECK_LE(fabs(slope + 0.5), 0.03);
    }
}

/* S03: the frequency of |S_n / n| >= 0.1 is below 1 / (n 0.01) and falls to 0. */
static void test_chebyshev_bound_and_weak_law(void)
{
    double last = 1;
    for (int i = 1; i < 4; i++) {
        Rng r;
        Deviation d = {NAN, NAN};
        rng_seed(&r, 300 + i);
        CHECK(lln_deviation(&r, STEP_SIGN, NS[i], REPS, 0.0, 0.1, &d) == 0);
        printf("  n = %ld: frequency %.4f\n", NS[i], d.freq);
        CHECK_LE(d.freq, VAR[STEP_SIGN] / (NS[i] * 0.01));
        CHECK(d.freq <= last);
        last = d.freq;
    }
    CHECK_LE(last, 0.001);
}

int main(void)
{
    RUN(test_uniform_moments);
    RUN(test_kolmogorov_smirnov_distance);
    RUN(test_deviation_shrinks_like_one_over_root_n);
    RUN(test_deviation_slope_is_minus_one_half);
    RUN(test_chebyshev_bound_and_weak_law);
    CHECK_DONE();
}
