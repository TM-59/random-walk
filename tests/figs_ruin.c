/* Figures and measured values of docs/theory/04-gamblers-ruin.md. */
#include "../src/ruin.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

enum { N = 20, K = 4, DOTS = 9, GAMES = 20000 };
static const double WIN[K] = {0.55, 0.5, 9.0 / 19, 0.4};
static const char *NAME[K] = {"p = 0.55", "p = 0.5", "p = 9/19", "p = 0.4"};
static const char *COLOR[K] = {"#2ca02c", "#222222", "#d62728", "#1f77b4"};

int figs_ruin(void)
{
    static double x[N + 1], h[K][N + 1], d[K][N + 1], sx[DOTS], sh[K][DOTS], sd[K][DOTS];
    static char dots[K][40];
    Series a[2 * K], b[2 * K];
    for (int k = 0; k < K; k++) {
        for (int i = 0; i <= N; i++) {
            x[i] = i;
            h[k][i] = ruin_probability(WIN[k], i, N);
            d[k][i] = ruin_duration(WIN[k], i, N);
        }
        for (int j = 0; j < DOTS; j++) {
            int i = 2 * (j + 1);
            Rng r;
            RuinSample s;
            rng_seed(&r, 9500 + 10 * k + j);
            if (ruin_simulate(&r, WIN[k], i, N, GAMES, &s) != 0) {
                return -1;
            }
            sx[j] = i;
            sh[k][j] = s.ruined;
            sd[k][j] = s.steps;
            fprintf(values, "| ruin | %s, %d of %d coins | ruined %.5f, formula %.5f; rounds %.3f, formula %.3f |\n",
                    NAME[k], i, N, s.ruined, h[k][i], s.steps, d[k][i]);
        }
        snprintf(dots[k], sizeof dots[k], "%s, 20 000 games", NAME[k]);
        a[2 * k] = (Series){NAME[k], x, h[k], N + 1, COLOR[k], SVG_LINE};
        a[2 * k + 1] = (Series){dots[k], sx, sh[k], DOTS, COLOR[k], SVG_DOTS};
        b[2 * k] = (Series){NAME[k], x, d[k], N + 1, COLOR[k], SVG_LINE};
        b[2 * k + 1] = (Series){dots[k], sx, sd[k], DOTS, COLOR[k], SVG_DOTS};
    }
    Chart ca = {"Probability of ruin with i of 20 coins", "starting coins i", "probability", 0, N, 0, 1,
                NULL, 0, 5};
    Chart cb = {"Expected length of the game with i of 20 coins", "starting coins i", "rounds", 0, N, 0,
                120, NULL, 0, 5};
    return svg_plot(fig_path("ruin-probability.svg"), &ca, a, 2 * K) |
           svg_plot(fig_path("ruin-duration.svg"), &cb, b, 2 * K);
}
