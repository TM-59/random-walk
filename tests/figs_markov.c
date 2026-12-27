/* Figures and measured values of docs/theory/05-markov-chain.md. */
#include "../src/markov.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

enum { RING = 7, BALLS = 10, URN = BALLS + 1 };
static const double pair[4] = {0.9, 0.1, 0.3, 0.7};
static double ring[RING * RING], urn[URN * URN];

static void build(void)
{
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

/* S11: the urn, by elimination and as time shares of one run. */
static int stationary(void)
{
    static double x[URN], pi[URN], time[URN];
    Rng r;
    rng_seed(&r, 1300);
    if (markov_stationary(urn, URN, pi) != 0 || markov_run(&r, urn, URN, 0, 100000, time) < 0) {
        return -1;
    }
    for (int i = 0; i < URN; i++) {
        x[i] = i;
        fprintf(values, "| markov stationary | urn, %d balls on the left | pi %.6f, time share %.6f |\n", i,
                pi[i], time[i]);
    }
    Series s[2] = {{"stationary distribution", x, pi, URN, "#555555", SVG_LINE},
                   {"time share of 100 000 steps", x, time, URN, "#d62728", SVG_DOTS}};
    Chart c = {"Ehrenfest's urn with 10 balls", "balls on the left side", "probability", 0, 10, 0, 0.3,
               NULL, 0, 5};
    return svg_plot(fig_path("markov-stationary.svg"), &c, s, 2);
}

/* S12: log10 of the distance from pi, started in state 0. */
static int rate(void)
{
    enum { T = 40, SHOWN = 11 };
    const double *chain[3] = {pair, ring, urn};
    const int size[3] = {2, RING, URN};
    const char *name[3] = {"two states, factor 0.6", "ring of 7, factor 0.8117",
                           "urn with 10 balls, factor 0.9"};
    const char *color[3] = {"#d62728", "#2ca02c", "#1f77b4"};
    static double t[T + 1], d[3][T + 1], sim[SHOWN];
    const long runs = 1000000;
    Series s[4];
    for (int k = 0; k < 3; k++) {
        double pi[URN], mu[URN] = {1}, next[URN];
        markov_stationary(chain[k], size[k], pi);
        fprintf(values, "| markov rate | %s | second eigenvalue %.10f |\n", name[k],
                markov_second_eigenvalue(chain[k], size[k], pi));
        for (int i = 0; i <= T; i++) {
            t[i] = i;
            d[k][i] = log10(markov_distance(mu, pi, size[k]));
            markov_step(chain[k], size[k], mu, next);
            memcpy(mu, next, sizeof mu);
        }
        s[k] = (Series){name[k], t, d[k], T + 1, color[k], SVG_LINE};
    }
    sim[0] = d[0][0]; /* every run is in state 0 at the start */
    for (int i = 1; i < SHOWN; i++) {
        Rng r;
        rng_seed(&r, 1310 + i);
        long there = 0;
        for (long k = 0; k < runs; k++) {
            there += markov_run(&r, pair, 2, 0, i, NULL) == 0;
        }
        double gap = fabs((double)there / runs - 0.75);
        sim[i] = log10(gap);
        fprintf(values, "| markov rate | two states, t = %d | simulated distance %.6f, theory %.6f |\n", i,
                gap, 0.25 * pow(0.6, i));
    }
    s[3] = (Series){"two states, a million runs", t, sim, SHOWN, "#222222", SVG_DOTS};
    Chart c = {"Distance from the stationary distribution", "steps t", "log10 d(t)", 0, T, -5, 0, NULL, 0,
               5};
    return svg_plot(fig_path("markov-rate.svg"), &c, s, 4);
}

/* S13: the variance of the time share of state 0 over stationary runs. */
static int variance(void)
{
    enum { K = 9, RUNS = 2000, M = 60 };
    static double nx[K], vy[K], x[M + 1], y[M + 1], free_draws[M + 1];
    for (int i = 0; i < K; i++) {
        long n = lround(pow(10, i / 2.0));
        double sq = 0;
        Rng r;
        rng_seed(&r, 1330 + i);
        for (int k = 0; k < RUNS; k++) {
            double time[2];
            markov_run(&r, pair, 2, rng_uniform(&r) < 0.75 ? 0 : 1, n, time);
            sq += (time[0] - 0.75) * (time[0] - 0.75) / RUNS;
        }
        nx[i] = log10((double)n);
        vy[i] = log10(sq);
        fprintf(values, "| markov variance | n = %ld | n Var = %.4f, formula %.4f |\n", n, n * sq,
                0.1875 * (4 - 1.2 * (1 - pow(0.6, n)) / (n * 0.16)));
    }
    for (int j = 0; j <= M; j++) {
        x[j] = 4.0 * j / M;
        double n = pow(10, x[j]);
        y[j] = log10(0.1875 / n * (4 - 1.2 * (1 - pow(0.6, n)) / (n * 0.16)));
        free_draws[j] = log10(0.1875 / n);
    }
    Series s[3] = {{"independent draws", x, free_draws, M + 1, "#aaaaaa", SVG_LINE},
                   {"formula, factor 0.6", x, y, M + 1, "#d62728", SVG_LINE},
                   {"2000 runs", nx, vy, K, "#222222", SVG_DOTS}};
    Chart c = {"Variance of the time share of state 0", "log10 n", "log10 of the variance", 0, 4, -5, 0,
               NULL, 0, 5};
    return svg_plot(fig_path("markov-variance.svg"), &c, s, 3);
}

int figs_markov(void)
{
    build();
    return stationary() | rate() | variance();
}
