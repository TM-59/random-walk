/* Brownian motion against theory: docs/theory/06-brownian-motion.md (S14-S16). Every band is
 * computed here from the moments of the normal law. */
#include "../src/brownian.h"
#include "../src/clt.h"
#include "check.h"

#include <math.h>

enum { FINE = 1 << 20 };
static double path[FINE + 1], finer[FINE + 1];

/* S14: the increments pass the Kolmogorov-Smirnov test. */
static void test_normal_draws(void)
{
    enum { DRAWS = 100000 };
    for (int seed = 1; seed <= 3; seed++) {
        Rng r;
        rng_seed(&r, 1400 + seed);
        for (int i = 0; i < DRAWS; i++) {
            path[i] = normal_draw(&r);
        }
        CHECK_LE(sqrt(DRAWS) * ks_normal(path, DRAWS), 1.628);
    }
}

/* The largest standard score of the mean of B(s) B(t) against min(s, t) over the 36 pairs of mesh
 * points; refined paths grow from one step by three halvings. */
static double worst_covariance_score(int refined, uint64_t seed)
{
    enum { N = 8, PATHS = 50000 };
    const double end = 2;
    static double sum[N + 1][N + 1];
    Rng r;
    rng_seed(&r, seed);
    for (int i = 0; i <= N; i++) {
        for (int j = 0; j <= N; j++) {
            sum[i][j] = 0;
        }
    }
    for (int k = 0; k < PATHS; k++) {
        double b[N + 1], c[N + 1];
        if (refined) {
            brownian_path(&r, end, 1, b);
            brownian_refine(&r, end, 1, b, c);
            brownian_refine(&r, end, 2, c, b);
            brownian_refine(&r, end, 4, b, c);
        } else {
            brownian_path(&r, end, N, c);
        }
        for (int i = 1; i <= N; i++) {
            for (int j = i; j <= N; j++) {
                sum[i][j] += c[i] * c[j] / PATHS;
            }
        }
    }
    double worst = 0;
    for (int i = 1; i <= N; i++) {
        for (int j = i; j <= N; j++) {
            double s = end * i / N, t = end * j / N; /* Var B(s)B(t) = st + s^2 for s <= t */
            double z = fabs(sum[i][j] - s) / sqrt((s * t + s * s) / PATHS);
            worst = isnan(worst) || z <= worst ? worst : z;
        }
    }
    return worst;
}

/* S14: the covariance min(s, t), built forwards and by halving the mesh. */
static void test_covariance_is_the_smaller_time(void)
{
    CHECK_LE(worst_covariance_score(0, 1410), 4);
    CHECK_LE(worst_covariance_score(1, 1411), 4);
}

/* S15: one path with 2^20 steps is within 1 % of t, and within 4 standard errors. */
static void test_quadratic_variation_at_a_fine_mesh(void)
{
    const double end[3] = {1, 2.5, 0.2};
    for (int k = 0; k < 3; k++) {
        Rng r;
        rng_seed(&r, 1420 + k);
        brownian_path(&r, end[k], FINE, path);
        double q = quadratic_variation(path, FINE);
        CHECK_REL(q, end[k], 0.01);
        CHECK_REL(q, end[k], 4 * sqrt(2.0 / FINE));
    }
}

/* S15: E(Q_n - t)^2 = 2 t^2 / n along paths whose mesh is halved again and again. */
static void test_quadratic_variation_error_falls_like_one_over_root_n(void)
{
    enum { PATHS = 2000, LEVELS = 11 }; /* n = 1, 2, 4, ..., 1024 */
    const double end = 3;
    double mean[LEVELS] = {0}, sq[LEVELS] = {0};
    Rng r;
    rng_seed(&r, 1430);
    for (int k = 0; k < PATHS; k++) {
        double *b = path, *c = finer;
        brownian_path(&r, end, 1, b);
        for (int l = 0; l < LEVELS; l++) {
            double e = quadratic_variation(b, 1L << l) - end;
            mean[l] += e / PATHS;
            sq[l] += e * e / PATHS;
            brownian_refine(&r, end, 1 << l, b, c);
            double *swap = b;
            b = c;
            c = swap;
        }
    }
    for (int l = 0; l < LEVELS; l += 2) {
        double n = 1L << l, var = 2 * end * end / n, kappa = 3 + 12 / n;
        CHECK_LE(fabs(mean[l]) / sqrt(var / PATHS), 4);
        CHECK_REL(sq[l], var, 4 * sqrt((kappa - 1) / PATHS));
    }
}

/* S16: the total variation is sqrt(2 n t / pi) and grows without end. */
static void test_total_variation_diverges(void)
{
    const double end = 1.5, pi = acos(-1.0);
    double last = 0;
    for (int l = 8; l <= 20; l += 4) {
        Rng r;
        rng_seed(&r, 1440 + l);
        double n = 1L << l;
        brownian_path(&r, end, 1 << l, path);
        double v = total_variation(path, 1L << l);
        CHECK_REL(v, sqrt(2 * n * end / pi), 4 * sqrt((pi / 2 - 1) / n));
        CHECK(v > last);
        last = v;
    }
}

/* S16: a smooth function is the other way round: its variation settles, its square sum vanishes. */
static void test_smooth_function_has_no_quadratic_variation(void)
{
    enum { N = 1000 };
    for (int k = 0; k <= N; k++) {
        path[k] = sin((double)k / N);
    }
    CHECK_REL(N * quadratic_variation(path, N), 0.5 + sin(2.0) / 4, 1e-5);
    CHECK_REL(total_variation(path, N), sin(1.0), 1e-12);
}

int main(void)
{
    RUN(test_normal_draws);
    RUN(test_covariance_is_the_smaller_time);
    RUN(test_quadratic_variation_at_a_fine_mesh);
    RUN(test_quadratic_variation_error_falls_like_one_over_root_n);
    RUN(test_total_variation_diverges);
    RUN(test_smooth_function_has_no_quadratic_variation);
    CHECK_DONE();
}
