/* Markov chains against theory: docs/theory/05-markov-chain.md (S11-S13). The stationary
 * distributions and eigenvalues of the three chains are written out here in closed form. */
#include "../src/markov.h"
#include "check.h"

#include <math.h>
#include <string.h>

enum { RING = 7, BALLS = 10, URN = BALLS + 1 };
static const double A = 0.1, B = 0.3; /* 0 -> 1 and 1 -> 0 of the two-state chain */

static double pair[4], ring[RING * RING], urn[URN * URN];

/* the two-state chain, the lazy walk on a ring and Ehrenfest's urn with a lazy step */
static void build(void)
{
    pair[0] = 1 - A;
    pair[1] = A;
    pair[2] = B;
    pair[3] = 1 - B;
    for (int i = 0; i < RING; i++) {
        ring[i * RING + i] = 0.5;
        ring[i * RING + (i + 1) % RING] = 0.25;
        ring[i * RING + (i + RING - 1) % RING] = 0.25;
    }
    for (int i = 0; i < URN; i++) {
        urn[i * URN + i] = 0.5;
        if (i > 0) {
            urn[i * URN + i - 1] = 0.5 * i / BALLS;
        }
        if (i < BALLS) {
            urn[i * URN + i + 1] = 0.5 * (BALLS - i) / BALLS;
        }
    }
}

/* the largest |got - want| and |got P - got|, NAN when any is */
static double worst_error(const double *p, int n, const double *want)
{
    double pi[URN], next[URN], worst = 0;
    CHECK(markov_stationary(p, n, pi) == 0);
    markov_step(p, n, pi, next);
    for (int i = 0; i < n; i++) {
        double e = fabs(pi[i] - want[i]) + fabs(next[i] - pi[i]);
        worst = isnan(worst) || e <= worst ? worst : e;
    }
    return worst;
}

/* S11: pi against (b, a) / (a + b), the uniform and the binomial distribution. */
static void test_stationary_distribution(void)
{
    double two[2] = {B / (A + B), A / (A + B)}, flat[RING], binomial[URN];
    for (int i = 0; i < RING; i++) {
        flat[i] = 1.0 / RING;
    }
    binomial[0] = pow(0.5, BALLS);
    for (int i = 1; i < URN; i++) {
        binomial[i] = binomial[i - 1] * (BALLS - i + 1) / i;
    }
    CHECK_LE(worst_error(pair, 2, two), 1e-14);
    CHECK_LE(worst_error(ring, RING, flat), 1e-14);
    CHECK_LE(worst_error(urn, URN, binomial), 1e-14);
}

/* The distance from pi after t steps, started in state 0. */
static double distance_after(const double *p, int n, int t)
{
    double pi[URN], mu[URN] = {1}, next[URN];
    markov_stationary(p, n, pi);
    for (int s = 0; s < t; s++) {
        markov_step(p, n, mu, next);
        memcpy(mu, next, sizeof mu);
    }
    return markov_distance(mu, pi, n);
}

/* S12: the second eigenvalue against 1 - a - b, (1 + cos(2 pi / m)) / 2 and 1 - 1 / N. */
static void test_second_eigenvalue(void)
{
    double pi[URN];
    markov_stationary(pair, 2, pi);
    CHECK_REL(markov_second_eigenvalue(pair, 2, pi), 1 - A - B, 1e-10);
    markov_stationary(ring, RING, pi);
    CHECK_REL(markov_second_eigenvalue(ring, RING, pi), (1 + cos(2 * acos(-1.0) / RING)) / 2, 1e-10);
    markov_stationary(urn, URN, pi);
    CHECK_REL(markov_second_eigenvalue(urn, URN, pi), 1 - 1.0 / BALLS, 1e-10);
}

/* S12: the distance itself, exactly for two states and by its ratio for the others. */
static void test_distance_shrinks_by_the_second_eigenvalue(void)
{
    for (int t = 0; t <= 20; t += 5) {
        CHECK_REL(distance_after(pair, 2, t), 0.25 * pow(0.6, t), 1e-10);
    }
    CHECK_REL(distance_after(ring, RING, 41) / distance_after(ring, RING, 40),
              (1 + cos(2 * acos(-1.0) / RING)) / 2, 1e-8);
    CHECK_REL(distance_after(urn, URN, 101) / distance_after(urn, URN, 100), 1 - 1.0 / BALLS, 1e-4);
}

/* S12: a million simulated chains approach pi at the predicted rate. */
static void test_empirical_distribution_converges_at_the_predicted_rate(void)
{
    const long chains = 1000000;
    double gap[6];
    for (int t = 1; t <= 5; t++) {
        Rng r;
        rng_seed(&r, 1100 + t);
        long there = 0;
        for (long c = 0; c < chains; c++) {
            int last = markov_run(&r, pair, 2, 0, t, NULL);
            there += last == 0;
            if (last < 0) {
                there = -chains;
                break;
            }
        }
        double want = 0.75 + 0.25 * pow(0.6, t), got = (double)there / chains;
        printf("  t = %d: P(state 0) = %.6f, theory %.6f\n", t, got, want);
        CHECK_LE(fabs(got - want) / sqrt(want * (1 - want) / chains), 4);
        gap[t] = got - 0.75;
    }
    /* four steps from t = 1 to t = 5; the error of gap[5] = 0.0194 dominates */
    double se = sqrt(0.7694 * 0.2306 / chains) / 0.01944 / 4;
    CHECK_REL(pow(gap[5] / gap[1], 0.25), 0.6, 4 * se);
}

/* S13: n Var(time share of state 0) of stationary runs against the finite-n formula. */
static void test_variance_of_the_time_average(void)
{
    enum { RUNS = 4000, N = 1000 };
    Rng r;
    rng_seed(&r, 1200);
    double sum = 0, sq = 0, lam = 1 - A - B, product = 0.75 * 0.25;
    for (int k = 0; k < RUNS; k++) {
        double time[2];
        int start = rng_uniform(&r) < 0.75 ? 0 : 1;
        markov_run(&r, pair, 2, start, N, time);
        sum += time[0] - 0.75;
        sq += (time[0] - 0.75) * (time[0] - 0.75);
    }
    double theory = product * ((1 + lam) / (1 - lam) - 2 * lam * (1 - pow(lam, N)) / (N * (1 - lam) * (1 - lam)));
    CHECK_LE(fabs(sum / RUNS), 4 * sqrt(theory / N / RUNS));
    CHECK_REL(N * sq / RUNS, theory, 4 * sqrt(2.0 / RUNS));
    CHECK(N * sq / RUNS > 3 * product); /* far from the 0.1875 of independent draws */
}

int main(void)
{
    build();
    RUN(test_stationary_distribution);
    RUN(test_second_eigenvalue);
    RUN(test_distance_shrinks_by_the_second_eigenvalue);
    RUN(test_empirical_distribution_converges_at_the_predicted_rate);
    RUN(test_variance_of_the_time_average);
    CHECK_DONE();
}
