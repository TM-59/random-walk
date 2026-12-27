/* The gambler's ruin against theory: docs/theory/04-gamblers-ruin.md (S09, S10). The one-step
 * equations are solved here by elimination, without the closed forms of src/ruin.c. */
#include "../src/ruin.h"
#include "check.h"

#include <math.h>

enum { N = 50, CASES = 6 };
static const long GAMES = 40000;

/* win probability, stake, goal; 9/19 is a bet on a colour with two zeros on the wheel */
static const struct {
    double p;
    int i, n;
} CASE[CASES] = {{0.5, 10, 20}, {0.5, 3, 50}, {9.0 / 19, 10, 20}, {0.49, 50, 100}, {0.6, 3, 20}, {0.45, 15, 20}};

/* Solve h[k] = c + p h[k + 1] + (1 - p) h[k - 1] for 0 < k < N with h[0] and h[N] given. */
static void solve(double p, double c, double *h)
{
    double a[N + 1], b[N + 1]; /* h[k] = a[k] + b[k] h[k + 1] */
    a[0] = h[0];
    b[0] = 0;
    for (int k = 1; k < N; k++) {
        double d = 1 - (1 - p) * b[k - 1];
        a[k] = (c + (1 - p) * a[k - 1]) / d;
        b[k] = p / d;
    }
    for (int k = N - 1; k > 0; k--) {
        h[k] = a[k] + b[k] * h[k + 1];
    }
}

/* S09, S10: the closed forms against the elimination for every stake. */
static void test_closed_forms_solve_the_one_step_equations(void)
{
    const double ps[4] = {0.3, 0.49, 0.5, 0.55};
    for (int j = 0; j < 4; j++) {
        double h[N + 1] = {1}, d[N + 1] = {0}, worst_h = 0, worst_d = 0;
        solve(ps[j], 0, h);
        solve(ps[j], 1, d);
        for (int k = 0; k <= N; k++) {
            double gh = fabs(ruin_probability(ps[j], k, N) - h[k]);
            double gd = fabs(ruin_duration(ps[j], k, N) - d[k]);
            worst_h = isnan(worst_h) || gh <= worst_h ? worst_h : gh;
            worst_d = isnan(worst_d) || gd <= worst_d ? worst_d : gd;
        }
        CHECK_LE(worst_h, 1e-12);
        CHECK_LE(worst_d, 1e-9);
    }
}

/* S09: the fair game is the limit p -> 1/2; a goal far away leaves (q / p)^i. */
static void test_limits_of_the_ruin_probability(void)
{
    CHECK_REL(ruin_probability(0.5, 7, 20), 0.65, 1e-15);
    CHECK_REL(ruin_probability(0.5 + 1e-9, 7, 20), 0.65, 1e-6);
    CHECK_REL(ruin_probability(0.6, 5, 400), pow(2.0 / 3, 5), 1e-12);
    CHECK_REL(ruin_probability(0.4, 5, 4000), 1.0, 1e-12);
}

/* S09: the share of ruined players within 4 standard errors of the formula. */
static void test_simulated_ruin_within_the_confidence_interval(void)
{
    for (int k = 0; k < CASES; k++) {
        Rng r;
        RuinSample s = {NAN, NAN, NAN};
        rng_seed(&r, 900 + k);
        CHECK(ruin_simulate(&r, CASE[k].p, CASE[k].i, CASE[k].n, GAMES, &s) == 0);
        double h = ruin_probability(CASE[k].p, CASE[k].i, CASE[k].n);
        printf("  p = %.4f, %d of %d: ruined %.5f, formula %.5f\n", CASE[k].p, CASE[k].i, CASE[k].n,
               s.ruined, h);
        CHECK_LE(fabs(s.ruined - h) / sqrt(h * (1 - h) / GAMES), 4);
    }
}

/* S10: the mean length of the games within 4 standard errors of the formula. */
static void test_simulated_duration_within_the_confidence_interval(void)
{
    for (int k = 0; k < CASES; k++) {
        Rng r;
        RuinSample s = {NAN, NAN, NAN};
        rng_seed(&r, 950 + k);
        CHECK(ruin_simulate(&r, CASE[k].p, CASE[k].i, CASE[k].n, GAMES, &s) == 0);
        double d = ruin_duration(CASE[k].p, CASE[k].i, CASE[k].n);
        printf("  p = %.4f, %d of %d: %.3f rounds, formula %.3f\n", CASE[k].p, CASE[k].i, CASE[k].n,
               s.steps, d);
        CHECK_LE(fabs(s.steps - d) / sqrt(s.variance / GAMES), 4);
    }
}

/* S09: the standard scores over 100 seeds have mean 0 and variance 1. */
static void test_simulated_ruin_is_unbiased(void)
{
    enum { SEEDS = 100, PLAYED = 2000 };
    double h = ruin_probability(9.0 / 19, 10, 20), sum = 0, sq = 0;
    for (int s = 0; s < SEEDS; s++) {
        Rng r;
        RuinSample out = {NAN, NAN, NAN};
        rng_seed(&r, 9000 + s);
        ruin_simulate(&r, 9.0 / 19, 10, 20, PLAYED, &out);
        double z = (out.ruined - h) / sqrt(h * (1 - h) / PLAYED);
        sum += z;
        sq += z * z;
    }
    CHECK_LE(fabs(sum / SEEDS), 4 / sqrt(SEEDS));
    CHECK_LE(fabs(sq / SEEDS - 1), 4 * sqrt(2.0 / SEEDS));
}

int main(void)
{
    RUN(test_closed_forms_solve_the_one_step_equations);
    RUN(test_limits_of_the_ruin_probability);
    RUN(test_simulated_ruin_within_the_confidence_interval);
    RUN(test_simulated_duration_within_the_confidence_interval);
    RUN(test_simulated_ruin_is_unbiased);
    CHECK_DONE();
}
