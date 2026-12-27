/* Figures and measured values of docs/theory/03-recurrence.md. */
#include "../src/polya.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

enum { N = 1000, K = 8, WALKS = 20000 };
static const char *COLOR[3] = {"#1f77b4", "#2ca02c", "#d62728"};
static const int STEPS[K] = {2, 6, 20, 60, 200, 600, 1200, 2000};
/* expected visits, and probability of a return, within 2n steps */
static double visits[3][N + 1], returned[3][N + 1], share[3][K];

static void compute(void)
{
    static double u[N + 1], f[N + 1];
    for (int d = 0; d < 3; d++) {
        polya_occupation(d + 1, N, u);
        polya_first_return(u, N, f);
        visits[d][0] = 1;
        for (int n = 1; n <= N; n++) {
            visits[d][n] = visits[d][n - 1] + u[n];
            returned[d][n] = returned[d][n - 1] + f[n];
        }
        for (int i = 0; i < K; i++) {
            Rng r;
            rng_seed(&r, 8000 + 10 * d + i);
            share[d][i] = (double)polya_returns(&r, d + 1, STEPS[i], WALKS) / WALKS;
            double p = returned[d][STEPS[i] / 2];
            fprintf(values, "| polya returned | %d D, %d steps | simulated %.5f, exact %.5f, standard error %.5f |\n",
                    d + 1, STEPS[i], share[d][i], p, sqrt(p * (1 - p) / WALKS));
        }
        fprintf(values, "| polya visits | %d D, %d steps | %.6f |\n", d + 1, 2 * N, visits[d][N]);
    }
    fprintf(values, "| polya 3d | without a limit on the steps | visits %.9f, return probability %.9f |\n",
            polya_visits(), 1 - 1 / polya_visits());
}

/* S06 */
static int return_curves(void)
{
    static double x[N], sx[K];
    static char names[6][40];
    Series s[6];
    for (int n = 1; n <= N; n++) {
        x[n - 1] = log10(2.0 * n);
    }
    for (int i = 0; i < K; i++) {
        sx[i] = log10(STEPS[i]);
    }
    for (int d = 0; d < 3; d++) {
        snprintf(names[2 * d], sizeof names[0], "%d D, exact", d + 1);
        snprintf(names[2 * d + 1], sizeof names[0], "%d D, 20 000 walks", d + 1);
        s[2 * d] = (Series){names[2 * d], x, returned[d] + 1, N, COLOR[d], SVG_LINE};
        s[2 * d + 1] = (Series){names[2 * d + 1], sx, share[d], K, COLOR[d], SVG_DOTS};
    }
    Chart c = {"Probability that the walk has returned", "log10 of the number of steps", "probability",
               0, 4, 0, 1, NULL, 0, 4};
    return svg_plot(fig_path("polya-returned.svg"), &c, s, 6);
}

/* S07 */
static int visit_curves(void)
{
    static double x[N];
    Series s[3];
    const char *names[3] = {"one dimension", "two dimensions", "three dimensions"};
    for (int n = 1; n <= N; n++) {
        x[n - 1] = log10(2.0 * n);
    }
    for (int d = 0; d < 3; d++) {
        s[d] = (Series){names[d], x, visits[d] + 1, N, COLOR[d], SVG_LINE};
    }
    Chart c = {"Expected number of visits to the origin", "log10 of the number of steps", "visits", 0, 4,
               0, 8, NULL, 0, 4};
    return svg_plot(fig_path("polya-visits.svg"), &c, s, 3);
}

/* S08: against 1 / sqrt(n) the exact curve ends in a straight line to the limit. */
static int space(void)
{
    static double x[N], sx[K], lx[2] = {0, 1}, ly[2];
    for (int n = 1; n <= N; n++) {
        x[n - 1] = 1 / sqrt(n);
    }
    for (int i = 0; i < K; i++) {
        sx[i] = 1 / sqrt(STEPS[i] / 2);
    }
    ly[0] = ly[1] = 1 - 1 / polya_visits();
    Series s[3] = {{"limit 0.3405", lx, ly, 2, "#aaaaaa", SVG_LINE},
                   {"exact", x, returned[2] + 1, N, COLOR[2], SVG_LINE},
                   {"20 000 walks", sx, share[2], K, "#222222", SVG_DOTS}};
    Chart c = {"Return probability in three dimensions", "1 / sqrt(n), 2n steps", "probability", 0, 1,
               0.15, 0.35, NULL, 0, 5};
    return svg_plot(fig_path("polya-3d.svg"), &c, s, 3);
}

int figs_polya(void)
{
    compute();
    return return_curves() | visit_curves() | space();
}
