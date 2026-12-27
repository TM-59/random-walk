/* Figures and measured values of docs/theory/06-brownian-motion.md. */
#include "../src/brownian.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

enum { LEVELS = 21, FINE = 1 << 20 };
static double b[FINE + 1], c[FINE + 1];

/* S14: one path at three meshes. */
static int refine(void)
{
    enum { KEEP = 3 };
    const int level[KEEP] = {4, 7, 10};
    static double x[KEEP][1025], y[KEEP][1025];
    Rng r;
    rng_seed(&r, 1500);
    brownian_path(&r, 1, 1, b);
    for (int l = 0; l <= level[KEEP - 1]; l++) {
        for (int k = 0; k < KEEP; k++) {
            for (int i = 0; l == level[k] && i <= 1 << l; i++) {
                x[k][i] = (double)i / (1 << l);
                y[k][i] = b[i];
            }
        }
        brownian_refine(&r, 1, 1 << l, b, c);
        memcpy(b, c, ((2u << l) + 1) * sizeof *b);
    }
    Series s[KEEP] = {{"1024 steps", x[2], y[2], 1025, "#9ecae1", SVG_LINE},
                      {"128 steps", x[1], y[1], 129, "#1f77b4", SVG_LINE},
                      {"16 steps", x[0], y[0], 17, "#d62728", SVG_LINE_DOTS}};
    Chart chart = {"One Brownian path at three meshes", "time", "B", 0, 1, -1.4, 0.6, NULL, 0, 5};
    return svg_plot(fig_path("brownian-refine.svg"), &chart, s, KEEP);
}

/* S15, S16: the two sums along the refinement of five paths, and of sin on [0, 1]. */
static int variation(void)
{
    enum { P = 5 };
    const char *color[P] = {"#1f77b4", "#d62728", "#2ca02c", "#9467bd", "#ff7f0e"};
    static double l2[LEVELS], l10[LEVELS], q[P][LEVELS], v[LEVELS], lq[LEVELS], sv[LEVELS], sq[LEVELS],
        up[LEVELS], down[LEVELS];
    static char name[P][16];
    Series s[P + 2];
    for (int p = 0; p < P; p++) {
        Rng r;
        rng_seed(&r, 1510 + p);
        brownian_path(&r, 1, 1, b);
        for (int l = 0; l < LEVELS; l++) {
            long n = 1L << l;
            q[p][l] = quadratic_variation(b, n);
            if (p == 0) {
                v[l] = log10(total_variation(b, n));
                lq[l] = log10(q[p][l]);
            }
            if (l % 5 == 0) {
                fprintf(values, "| brownian variation | path %d, n = 2^%d | Q = %.6f, V = %.3f (mean %.3f) |\n",
                        p + 1, l, q[p][l], total_variation(b, n), sqrt(2 * n / acos(-1.0)));
            }
            if (l + 1 < LEVELS) {
                brownian_refine(&r, 1, (int)n, b, c);
                memcpy(b, c, (size_t)(2 * n + 1) * sizeof *b);
            }
        }
        snprintf(name[p], sizeof name[p], "path %d", p + 1);
        s[p] = (Series){name[p], l2, q[p], LEVELS, color[p], SVG_LINE_DOTS};
    }
    for (int l = 0; l < LEVELS; l++) {
        long n = 1L << l;
        l2[l] = l;
        l10[l] = log10((double)n);
        up[l] = 1 + 2 * sqrt(2.0 / n);
        down[l] = 1 - 2 * sqrt(2.0 / n);
        for (long k = 0; k <= n; k++) {
            b[k] = sin((double)k / n);
        }
        sv[l] = log10(total_variation(b, n));
        sq[l] = log10(quadratic_variation(b, n));
    }
    s[P] = (Series){"1 + 2 sqrt(2 / n)", l2, up, LEVELS, "#999999", SVG_LINE};
    s[P + 1] = (Series){"1 - 2 sqrt(2 / n)", l2, down, LEVELS, "#999999", SVG_LINE};
    Chart a = {"Quadratic variation while the mesh is halved", "log2 n", "Q", 0, 20, 0, 4, NULL, 0, 4};
    Series t[4] = {{"path 1, total variation V", l10, v, LEVELS, "#1f77b4", SVG_LINE_DOTS},
                   {"path 1, quadratic variation Q", l10, lq, LEVELS, "#d62728", SVG_LINE_DOTS},
                   {"sin, total variation V", l10, sv, LEVELS, "#1f77b4", SVG_LINE},
                   {"sin, quadratic variation Q", l10, sq, LEVELS, "#d62728", SVG_LINE}};
    Chart d = {"Rough and smooth: sums of steps", "log10 n", "log10 of the sum", 0, 6, -6, 4, NULL, 0, 5};
    return svg_plot(fig_path("brownian-quadratic.svg"), &a, s, P + 2) |
           svg_plot(fig_path("brownian-variation.svg"), &d, t, 4);
}

int figs_brownian(void)
{
    return refine() | variation();
}
