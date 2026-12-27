/* Figures and measured values of docs/theory/02-central-limit-theorem.md. */
#include "../src/clt.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

enum { REPS = 2000 };
static const char *KIND[3] = {"sign", "uniform", "exponential"};
static const char *COLOR[3] = {"#d62728", "#2ca02c", "#1f77b4"};

/* S04: the empirical distribution of standardised sums of the exponential step. */
static int cdf(void)
{
    enum { K = 3, M = 200 };
    const long ns[K] = {1, 4, 1000};
    static double z[K][REPS], f[REPS], x[M + 1], phi[M + 1];
    static char names[K][32];
    Series s[K + 1];
    for (int i = 0; i < REPS; i++) {
        f[i] = (i + 0.5) / REPS;
    }
    for (int k = 0; k < K; k++) {
        Rng r;
        rng_seed(&r, 4000 + k);
        clt_sample(&r, STEP_EXPONENTIAL, ns[k], REPS, z[k]);
        double d = ks_normal(z[k], REPS); /* sorts the sums */
        fprintf(values, "| clt cdf | exponential, n = %ld | D = %.4f, sqrt(R) D = %.3f |\n", ns[k], d,
                sqrt(REPS) * d);
        snprintf(names[k], sizeof names[k], "n = %ld", ns[k]);
        s[k] = (Series){names[k], z[k], f, REPS, COLOR[k], SVG_LINE};
    }
    for (int j = 0; j <= M; j++) {
        x[j] = -4 + 8.0 * j / M;
        phi[j] = normal_cdf(x[j]);
    }
    s[K] = (Series){"normal law", x, phi, M + 1, "#222222", SVG_LINE};
    Chart c = {"Standardised sums of n exponential steps", "z", "share of sums <= z", -4, 4, 0, 1,
               NULL, 0, 8};
    return svg_plot(fig_path("clt-cdf.svg"), &c, s, K + 1);
}

/* S04: sqrt(R) D against log10 n for the three steps, with the 1 % point. */
static int statistic(void)
{
    enum { K = 13 };
    static double nx[K], d[3][K], lx[2] = {0, 4}, ly[2] = {1.628, 1.628}, z[REPS];
    static char names[3][32];
    Series s[4];
    for (int kind = 0; kind < 3; kind++) {
        for (int i = 0; i < K; i++) {
            long n = lround(pow(10, i / 3.0));
            Rng r;
            rng_seed(&r, 4100 + 20 * kind + i);
            clt_sample(&r, kind, n, REPS, z);
            nx[i] = log10((double)n);
            d[kind][i] = sqrt(REPS) * ks_normal(z, REPS);
            fprintf(values, "| clt ks | %s, n = %ld | sqrt(R) D = %.3f |\n", KIND[kind], n, d[kind][i]);
        }
        snprintf(names[kind], sizeof names[kind], "%s step", KIND[kind]);
        s[kind] = (Series){names[kind], nx, d[kind], K, COLOR[kind], SVG_LINE_DOTS};
    }
    s[3] = (Series){"1 % point, 1.628", lx, ly, 2, "#555555", SVG_LINE};
    Chart c = {"Kolmogorov-Smirnov test of 2000 standardised sums", "log10 n", "sqrt(R) D", 0, 4, 0,
               16, NULL, 0, 8};
    return svg_plot(fig_path("clt-ks.svg"), &c, s, 4);
}

/* S05: the exact distance and the two limits. */
static int distance(void)
{
    enum { K = 14 };
    static double nx[2][K], d[2][K], lx[2] = {0, 4}, ly[2][2];
    const int kinds[2] = {STEP_SIGN, STEP_EXPONENTIAL};
    const double limit[2] = {0.3989422804, 0.1329807601};
    for (int k = 0; k < 2; k++) {
        for (int i = 0; i < K; i++) {
            long n = 1L << i; /* 1, 2, 4, ..., 8192: even from the second on */
            nx[k][i] = log10((double)n);
            double exact = clt_distance(kinds[k], n);
            d[k][i] = log10(exact);
            fprintf(values, "| clt distance | %s, n = %ld | d_n = %.6f, sqrt(n) d_n = %.6f (limit %.6f) |\n",
                    KIND[kinds[k]], n, exact, sqrt((double)n) * exact, limit[k]);
        }
        ly[k][0] = log10(limit[k]);
        ly[k][1] = log10(limit[k]) - 2;
    }
    Series s[4] = {{"0.3989 / sqrt(n)", lx, ly[0], 2, COLOR[0], SVG_LINE},
                   {"sign step, exact", nx[0], d[0], K, COLOR[0], SVG_DOTS},
                   {"0.1330 / sqrt(n)", lx, ly[1], 2, COLOR[2], SVG_LINE},
                   {"exponential step, exact", nx[1], d[1], K, COLOR[2], SVG_DOTS}};
    Chart c = {"Distance of the standardised sum from the normal law", "log10 n", "log10 d_n", 0, 4,
               -3, 0, NULL, 0, 4};
    return svg_plot(fig_path("clt-distance.svg"), &c, s, 4);
}

int figs_clt(void)
{
    return cdf() | statistic() | distance();
}
