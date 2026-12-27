/* Regenerates the figures of docs/theory and the measured values quoted there:
 *   ./theory_figs docs/theory/figures
 * The figures of page 1 are here; each further model has its own tests/figs_<model>.c.
 * Every random number comes from src/walk.c with a fixed seed; nothing is drawn by hand. */
#include "../src/svg.h"
#include "../src/walk.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

enum { REPS = 2000 };
static const double MU[3] = {0.0, 0.5, 1.0};
static const double VAR[3] = {1.0, 1.0 / 12, 1.0};
static const char *KIND[3] = {"sign", "uniform", "exponential"};
static char dir[512];
FILE *values;

const char *fig_path(const char *name)
{
    static char buf[600];
    snprintf(buf, sizeof buf, "%s/%s", dir, name);
    return buf;
}

/* S01: a histogram of 100 000 uniform numbers in 20 bins. */
static int uniform(void)
{
    enum { B = 20, N = 100000 };
    static double bx[B], count[B], lx[2] = {0, 1}, mid[2], lo[2], hi[2];
    Rng r;
    rng_seed(&r, 7);
    for (long i = 0; i < N; i++) {
        count[(int)(rng_uniform(&r) * B)] += 1;
    }
    double expect = (double)N / B, band = 2 * sqrt(expect * (1 - 1.0 / B));
    int outside = 0;
    for (int b = 0; b < B; b++) {
        bx[b] = (b + 0.5) / B;
        outside += fabs(count[b] - expect) > band;
    }
    for (int b = 0; b < B; b++) {
        count[b] /= 1000; /* plotted in thousands */
    }
    mid[0] = mid[1] = expect / 1000;
    lo[0] = lo[1] = (expect - band) / 1000;
    hi[0] = hi[1] = (expect + band) / 1000;
    Rng k;
    rng_seed(&k, 7);
    fprintf(values, "| uniform | 100 000 numbers, seed 7 | %d of 20 bins outside the 2-sigma band; "
                    "sqrt(n) D_n = %.4f |\n",
            outside, sqrt((double)N) * ks_uniform(&k, N));
    Series s[4] = {{"count per bin", bx, count, B, "#1f77b4", SVG_DOTS},
                   {"expected 5000", lx, mid, 2, "#555555", SVG_LINE},
                   {"lower band, 2 sd", lx, lo, 2, "#aaaaaa", SVG_LINE},
                   {"upper band, 2 sd", lx, hi, 2, "#aaaaaa", SVG_LINE}};
    Chart c = {"Uniform numbers: counts in 20 bins", "u", "count (thousands)", 0, 1, 4.6, 5.6, NULL,
               0, 5};
    return svg_plot(fig_path("uniform.svg"), &c, s, 4);
}

/* S02: log10 sqrt(D_n) against log10 n for the three steps, with sigma / sqrt(n). */
static int deviation(void)
{
    enum { K = 7 };
    const long ns[K] = {3, 10, 30, 100, 300, 1000, 3000};
    const char *colors[3] = {"#d62728", "#2ca02c", "#1f77b4"};
    static double nx[K], dy[3][K], lx[2], ly[3][2];
    static char names[3][40], lnames[3][40];
    Series s[6];
    for (int kind = 0; kind < 3; kind++) {
        for (int i = 0; i < K; i++) {
            Rng r;
            Deviation d;
            rng_seed(&r, 1000 + 10 * kind + i);
            lln_deviation(&r, kind, ns[i], REPS, MU[kind], 1.0, &d);
            nx[i] = log10((double)ns[i]);
            dy[kind][i] = 0.5 * log10(d.msd);
            fprintf(values, "| deviation | %s, n = %ld | n D_n / sigma^2 = %.4f |\n", KIND[kind],
                    ns[i], ns[i] * d.msd / VAR[kind]);
        }
        lx[0] = nx[0];
        lx[1] = nx[K - 1];
        ly[kind][0] = 0.5 * log10(VAR[kind] / ns[0]);
        ly[kind][1] = 0.5 * log10(VAR[kind] / ns[K - 1]);
        snprintf(names[kind], sizeof names[kind], "%s step", KIND[kind]);
        snprintf(lnames[kind], sizeof lnames[kind], "sigma / sqrt(n), %s", KIND[kind]);
        s[2 * kind] = (Series){names[kind], nx, dy[kind], K, colors[kind], SVG_DOTS};
        s[2 * kind + 1] = (Series){lnames[kind], lx, ly[kind], 2, colors[kind], SVG_LINE};
    }
    Chart c = {"Root-mean-square deviation of the sample mean", "log10 n",
               "log10 sqrt(D_n)", 0.4, 3.6, -3, 1, NULL, 0, 8};
    return svg_plot(fig_path("deviation.svg"), &c, s, 6);
}

/* S02: running means of five simple random walks against log10 n. */
static int paths(void)
{
    enum { P = 5, M = 400, NMAX = 100000 };
    const char *colors[P] = {"#1f77b4", "#d62728", "#2ca02c", "#9467bd", "#ff7f0e"};
    static double x[M + 1], y[P][M + 1], up[M + 1], down[M + 1];
    static char names[P][24];
    Series s[P + 2];
    for (int j = 0; j <= M; j++) {
        x[j] = 1 + 4.0 * j / M; /* log10 n from 1 to 5 */
        double n = pow(10, x[j]);
        up[j] = 3 / sqrt(n);
        down[j] = -up[j];
    }
    for (int p = 0; p < P; p++) {
        Rng r;
        rng_seed(&r, 2000 + p);
        double sum = 0;
        long n = 0;
        for (int j = 0; j <= M; j++) {
            long target = lround(pow(10, x[j]));
            while (n < target) {
                sum += step_draw(&r, STEP_SIGN);
                n++;
            }
            y[p][j] = sum / n;
        }
        snprintf(names[p], sizeof names[p], "walk %d", p + 1);
        s[p] = (Series){names[p], x, y[p], M + 1, colors[p], SVG_LINE};
        fprintf(values, "| paths | walk %d, seed %d | S_n / n at n = 100 000: %.5f (3 / sqrt(n) = %.5f) |\n",
                p + 1, 2000 + p, y[p][M], up[M]);
    }
    s[P] = (Series){"+3 / sqrt(n)", x, up, M + 1, "#555555", SVG_LINE};
    s[P + 1] = (Series){"-3 / sqrt(n)", x, down, M + 1, "#555555", SVG_LINE};
    Chart c = {"Running means of simple random walks", "log10 n", "S_n / n", 1, 5, -1, 1.4, NULL,
               0, 8};
    return svg_plot(fig_path("paths.svg"), &c, s, P + 2);
}

/* S03: the frequency of |S_n / n| >= 0.1, Chebyshev's bound and the normal approximation. */
static int chebyshev(void)
{
    enum { K = 9, M = 200 };
    const long ns[K] = {10, 30, 100, 200, 300, 500, 1000, 2000, 3000};
    static double nx[K], fy[K], cx[M + 1], cheb[M + 1], normal[M + 1];
    for (int i = 0; i < K; i++) {
        Rng r;
        Deviation d;
        rng_seed(&r, 3000 + i);
        lln_deviation(&r, STEP_SIGN, ns[i], REPS, 0.0, 0.1, &d);
        nx[i] = log10((double)ns[i]);
        fy[i] = d.freq;
        fprintf(values, "| chebyshev | n = %ld | frequency %.4f, bound %.4f, normal %.4f |\n", ns[i],
                d.freq, fmin(1, 100.0 / ns[i]), erfc(0.1 * sqrt((double)ns[i]) / sqrt(2.0)));
    }
    for (int j = 0; j <= M; j++) {
        cx[j] = 1 + 2.5 * j / M;
        double n = pow(10, cx[j]);
        cheb[j] = fmin(1, 100 / n);
        normal[j] = erfc(0.1 * sqrt(n) / sqrt(2.0));
    }
    Series s[3] = {{"Chebyshev bound min(1, 100 / n)", cx, cheb, M + 1, "#555555", SVG_LINE},
                   {"normal approximation", cx, normal, M + 1, "#2ca02c", SVG_LINE},
                   {"frequency over 2000 walks", nx, fy, K, "#d62728", SVG_DOTS}};
    Chart c = {"Frequency of |S_n / n| >= 0.1", "log10 n", "frequency", 1, 3.5, 0, 1.3, NULL, 0,
               5};
    return svg_plot(fig_path("chebyshev.svg"), &c, s, 3);
}

int main(int argc, char **argv)
{
    if (argc != 2 || strlen(argv[1]) >= sizeof dir) {
        fprintf(stderr, "usage: %s <output directory>\n", argv[0]);
        return 2;
    }
    strcpy(dir, argv[1]);
    values = fopen(fig_path("values.md"), "w");
    if (!values) {
        perror("values.md");
        return 1;
    }
    fprintf(values, "# Measured values\n\nWritten by `make theory-figs` (tests/theory_figs.c); "
                    "do not edit by hand.\n\nR = %d replications per point; every seed is fixed.\n\n"
                    "| Figure | Point | Value |\n|---|---|---|\n",
            REPS);
    int bad = uniform() | deviation() | paths() | chebyshev() | figs_clt() | figs_polya() | figs_ruin() | figs_markov() | figs_brownian();
    if (fclose(values) != 0 || bad) {
        fprintf(stderr, "theory_figs: could not write every figure\n");
        return 1;
    }
    return 0;
}
