/* The central limit theorem against theory: docs/theory/02-central-limit-theorem.md (S04, S05). The
 * critical values, the normal quantiles and the limits are written out here again. */
#include "../src/clt.h"
#include "check.h"

#include <math.h>
#include <stdlib.h>

enum { REPS = 2000 };
static const char *NAME[3] = {"sign", "uniform", "exponential"};

/* The Kolmogorov-Smirnov distance of REPS standardised sums from the normal law. */
static double sampled_distance(int kind, long n, uint64_t seed)
{
    static double z[REPS];
    Rng r;
    rng_seed(&r, seed);
    return clt_sample(&r, kind, n, REPS, z) == 0 ? ks_normal(z, REPS) : NAN;
}

/* S04: the normal distribution function at tabulated quantiles. */
static void test_normal_distribution_function(void)
{
    CHECK_LE(fabs(normal_cdf(0) - 0.5), 1e-15);
    CHECK_LE(fabs(normal_cdf(1.959963984540054) - 0.975), 1e-14);
    CHECK_LE(fabs(normal_cdf(-2.3263478740408408) - 0.01), 1e-14);
    double missing[3] = {-1, NAN, 1};
    CHECK(isnan(ks_normal(missing, 3)));
}

/* S04: sqrt(R) D is above the 1 % point for one step and below it for 10 000 steps. */
static void test_sums_pass_the_normality_test_as_n_grows(void)
{
    for (int kind = 0; kind < 3; kind++) {
        double one = sqrt(REPS) * sampled_distance(kind, 1, 400 + kind);
        double many = sqrt(REPS) * sampled_distance(kind, 10000, 410 + kind);
        printf("  %s step: sqrt(R) D = %.3f for n = 1, %.3f for n = 10 000\n", NAME[kind], one, many);
        CHECK(one > 1.628);
        CHECK_LE(many, 1.628);
    }
}

/* S04: the mean and variance of the standardised sums, over 40 seeds. */
static void test_standardised_sums_have_mean_zero_and_variance_one(void)
{
    enum { SEEDS = 40 };
    static double z[REPS];
    for (int kind = 0; kind < 3; kind++) {
        double sum = 0, sq = 0;
        for (int s = 0; s < SEEDS; s++) {
            Rng r;
            rng_seed(&r, 5000 + 100 * kind + s);
            if (clt_sample(&r, kind, 100, REPS, z) != 0) {
                sum = NAN;
                break;
            }
            for (int i = 0; i < REPS; i++) {
                sum += z[i];
                sq += z[i] * z[i];
            }
        }
        double total = (double)SEEDS * REPS;
        CHECK_LE(fabs(sum / total), 4 / sqrt(total));
        CHECK_LE(fabs(sq / total - 1), 4 * sqrt(2.06 / total));
    }
}

/* S05: the sampled distance follows the exact one within the 0.1 % point of Kolmogorov's law. */
static void test_sampled_distance_follows_the_exact_one(void)
{
    const int kinds[2] = {STEP_SIGN, STEP_EXPONENTIAL};
    const long ns[4] = {1, 4, 16, 64};
    for (int k = 0; k < 2; k++) {
        for (int i = 0; i < 4; i++) {
            double gap = sampled_distance(kinds[k], ns[i], 420 + 10 * k + i) - clt_distance(kinds[k], ns[i]);
            CHECK_LE(fabs(gap), 1.950 / sqrt(REPS));
        }
    }
}

/* S05: the exact distance for one and two steps by hand. */
static void test_exact_distance_for_few_steps(void)
{
    /* one sign step: at z = 1 from the left F = 1/2 against Phi(1); two: the jump at 0 */
    CHECK_REL(clt_distance(STEP_SIGN, 1), 0.3413447460685429, 1e-12);
    CHECK_REL(clt_distance(STEP_SIGN, 2), 0.25, 1e-12);
    /* one exponential step: F = 0 at z = -1 against Phi(-1) */
    CHECK_REL(clt_distance(STEP_EXPONENTIAL, 1), 0.15865525393145705, 1e-12);
    CHECK(isnan(clt_distance(STEP_UNIFORM, 1)) && isnan(clt_distance(STEP_SIGN, 0)));
}

/* S05: sqrt(n) d_n tends to 1 / sqrt(2 pi) and to 2 / (6 sqrt(2 pi)). */
static void test_distance_falls_like_one_over_root_n(void)
{
    double root = sqrt(2 * acos(-1.0));
    CHECK_REL(100 * clt_distance(STEP_SIGN, 10000), 1 / root, 1e-4);
    CHECK_REL(100 * clt_distance(STEP_EXPONENTIAL, 10000), 1 / (3 * root), 1e-3);
}

/* S05: Berry-Esseen with C = 0.4748, E|X - mu|^3 = 1 and 12 / e - 2, for every n up to 300. */
static void test_berry_esseen_bound(void)
{
    double sign = 0, expo = 0;
    for (long n = 1; n <= 300; n++) {
        double a = sqrt((double)n) * clt_distance(STEP_SIGN, n);
        double b = sqrt((double)n) * clt_distance(STEP_EXPONENTIAL, n);
        sign = isnan(sign) || a <= sign ? sign : a; /* a NAN is kept, and fails below */
        expo = isnan(expo) || b <= expo ? expo : b;
    }
    CHECK_LE(sign, 0.4748);
    CHECK_LE(expo, 0.4748 * (12 / exp(1.0) - 2));
}

int main(void)
{
    RUN(test_normal_distribution_function);
    RUN(test_sums_pass_the_normality_test_as_n_grows);
    RUN(test_standardised_sums_have_mean_zero_and_variance_one);
    RUN(test_sampled_distance_follows_the_exact_one);
    RUN(test_exact_distance_for_few_steps);
    RUN(test_distance_falls_like_one_over_root_n);
    RUN(test_berry_esseen_bound);
    CHECK_DONE();
}
