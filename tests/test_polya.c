/* Recurrence of random walks against theory: docs/theory/03-recurrence.md (S06-S08). The lattice is
 * enumerated and the closed form of Watson's integral is written out here, independently of
 * src/polya.c. */
#include "../src/polya.h"
#include "check.h"

#include <math.h>
#include <string.h>

enum { N = 500, SIDE = 27, MID = 13 };

static double pi(void)
{
    return acos(-1.0);
}

/* The sum of f[1..n]: the probability of a return within 2n steps. */
static double returned(int dim, int n)
{
    static double u[2 * N + 1], f[2 * N + 1];
    double sum = 0;
    if (polya_occupation(dim, n, u) != 0) {
        return NAN;
    }
    polya_first_return(u, n, f);
    for (int k = 1; k <= n; k++) {
        sum += f[k];
    }
    return sum;
}

/* S06: u and f against the walk pushed step by step over a grid too large to leave in 12 steps. */
static void test_occupation_and_first_return_by_enumeration(void)
{
    static double p[SIDE][SIDE][SIDE], q[SIDE][SIDE][SIDE];
    for (int dim = 1; dim <= 3; dim++) {
        double u[7], f[7], worst = 0;
        CHECK(polya_occupation(dim, 6, u) == 0);
        polya_first_return(u, 6, f);
        for (int absorb = 0; absorb < 2; absorb++) {
            memset(p, 0, sizeof p);
            p[MID][MID][MID] = 1;
            for (int step = 1; step <= 12; step++) {
                memset(q, 0, sizeof q);
                for (int x = 1; x < SIDE - 1; x++) {
                    for (int y = 1; y < SIDE - 1; y++) {
                        for (int z = 1; z < SIDE - 1; z++) {
                            double s = p[x - 1][y][z] + p[x + 1][y][z];
                            s += dim > 1 ? p[x][y - 1][z] + p[x][y + 1][z] : 0;
                            s += dim > 2 ? p[x][y][z - 1] + p[x][y][z + 1] : 0;
                            q[x][y][z] = s / (2 * dim);
                        }
                    }
                }
                memcpy(p, q, sizeof p);
                if (step % 2 == 0) {
                    double gap = fabs(p[MID][MID][MID] - (absorb ? f : u)[step / 2]);
                    worst = gap <= worst ? worst : gap;
                }
                if (absorb) {
                    p[MID][MID][MID] = 0;
                }
            }
        }
        CHECK_LE(worst, 1e-14);
    }
}

/* S07: in one dimension the visits add up to (2n + 1) u_n and 1 - F_n = u_n. */
static void test_one_dimension_returns_surely(void)
{
    static double u[N + 1];
    double visits = 0;
    CHECK(polya_occupation(1, N, u) == 0);
    for (int k = 0; k <= N; k++) {
        visits += u[k];
    }
    CHECK_REL(visits, (2 * N + 1) * u[N], 1e-12);
    CHECK_REL(1 - returned(1, N), u[N], 1e-10);
    CHECK_REL(u[N] * sqrt(pi() * N), 1.0, 1.0 / N);
}

/* S07: in two dimensions the visits grow by ln 2 / pi at every doubling, without end. */
static void test_two_dimensions_visits_grow_like_the_logarithm(void)
{
    static double u[2 * N + 1];
    double more = 0;
    CHECK(polya_occupation(2, 2 * N, u) == 0);
    for (int k = N + 1; k <= 2 * N; k++) {
        more += u[k];
    }
    CHECK_REL(more, log(2.0) / pi(), 1.0 / N);
    CHECK(returned(2, 2 * N) > returned(2, N));
}

/* S08: Watson's integral against Glasser and Zucker's product of gamma functions. */
static void test_three_dimensions_visits_against_the_closed_form(void)
{
    double g = tgamma(1.0 / 24) * tgamma(5.0 / 24) * tgamma(7.0 / 24) * tgamma(11.0 / 24);
    double visits = sqrt(6.0) / (32 * pi() * pi() * pi()) * g;
    CHECK_REL(polya_visits(), visits, 1e-9);
    CHECK_REL(1 - 1 / polya_visits(), 0.340537, 2e-6);
}

/* S08: the exact series up to 2N steps, with the tail of the local limit theorem. */
static void test_three_dimensions_return_probability_from_the_series(void)
{
    static double u[N + 1];
    double visits = 0;
    CHECK(polya_occupation(3, N, u) == 0);
    for (int k = 0; k <= N; k++) {
        visits += u[k];
    }
    visits += 4 * pow(3 / (4 * pi()), 1.5) / sqrt(N + 0.5);
    CHECK_REL(1 - 1 / visits, 0.340537, 1e-4);
}

/* S08: simulated walks, 1000 steps each, against the exact finite-time probability. */
static void test_simulated_walks_return_as_often_as_predicted(void)
{
    const long walks[3] = {20000, 20000, 200000};
    for (int dim = 1; dim <= 3; dim++) {
        Rng r;
        rng_seed(&r, 600 + dim);
        double want = returned(dim, N), n = (double)walks[dim - 1];
        double got = polya_returns(&r, dim, 2 * N, walks[dim - 1]) / n;
        printf("  %d dimension(s): returned %.5f, exact %.5f\n", dim, got, want);
        CHECK_LE(fabs(got - want) / sqrt(want * (1 - want) / n), 4);
    }
}

/* S08: the standard scores over 100 seeds have mean 0 and variance 1. */
static void test_simulated_returns_are_unbiased(void)
{
    enum { SEEDS = 100, WALKS = 2000 };
    double want = returned(3, 50), sum = 0, sq = 0;
    for (int s = 0; s < SEEDS; s++) {
        Rng r;
        rng_seed(&r, 7000 + s);
        double got = (double)polya_returns(&r, 3, 100, WALKS) / WALKS;
        double z = (got - want) / sqrt(want * (1 - want) / WALKS);
        sum += z;
        sq += z * z;
    }
    CHECK_LE(fabs(sum / SEEDS), 4 / sqrt(SEEDS));
    CHECK_LE(fabs(sq / SEEDS - 1), 4 * sqrt(2.0 / SEEDS));
}

int main(void)
{
    RUN(test_occupation_and_first_return_by_enumeration);
    RUN(test_one_dimension_returns_surely);
    RUN(test_two_dimensions_visits_grow_like_the_logarithm);
    RUN(test_three_dimensions_visits_against_the_closed_form);
    RUN(test_three_dimensions_return_probability_from_the_series);
    RUN(test_simulated_walks_return_as_often_as_predicted);
    RUN(test_simulated_returns_are_unbiased);
    CHECK_DONE();
}
