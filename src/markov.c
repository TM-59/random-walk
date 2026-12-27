/* Finite Markov chains: the stationary distribution and the rate of convergence to it.
 * Theory: docs/theory/05-markov-chain.md. */
#include "markov.h"

#include <math.h>
#include <string.h>

/* S11: Grassmann, Taksar and Heyman. State k is removed by sending what enters it on to the states
 * below k in the proportions of row k; pi is then built up from state 0. */
int markov_stationary(const double *p, int n, double *pi)
{
    double a[MARKOV_MAX * MARKOV_MAX], total = 1;
    if (n < 1 || n > MARKOV_MAX) {
        return -1;
    }
    memcpy(a, p, (size_t)(n * n) * sizeof *a);
    for (int k = n - 1; k > 0; k--) {
        double out = 0;
        for (int j = 0; j < k; j++) {
            out += a[k * n + j];
        }
        if (!(out > 0)) {
            return -1;
        }
        for (int i = 0; i < k; i++) {
            a[i * n + k] /= out;
            for (int j = 0; j < k; j++) {
                a[i * n + j] += a[i * n + k] * a[k * n + j];
            }
        }
    }
    pi[0] = 1;
    for (int k = 1; k < n; k++) {
        pi[k] = 0;
        for (int i = 0; i < k; i++) {
            pi[k] += pi[i] * a[i * n + k];
        }
        total += pi[k];
    }
    for (int k = 0; k < n; k++) {
        pi[k] /= total;
    }
    return 0;
}

void markov_step(const double *p, int n, const double *mu, double *next)
{
    for (int j = 0; j < n; j++) {
        next[j] = 0;
        for (int i = 0; i < n; i++) {
            next[j] += mu[i] * p[i * n + j];
        }
    }
}

/* S12 */
double markov_distance(const double *a, const double *b, int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += fabs(a[i] - b[i]);
    }
    return sum / 2;
}

/* S12: power iteration on the difference of two distributions, whose entries add up to 0. The part
 * along pi that rounding brings back is removed in every step. */
double markov_second_eigenvalue(const double *p, int n, const double *pi)
{
    double v[MARKOV_MAX], next[MARKOV_MAX], factor = 0;
    if (n < 2 || n > MARKOV_MAX) {
        return NAN;
    }
    for (int i = 0; i < n; i++) {
        v[i] = (i == 0) - pi[i];
    }
    for (int t = 0; t < 5000; t++) {
        double sum = 0, before = 0, after = 0;
        markov_step(p, n, v, next);
        for (int i = 0; i < n; i++) {
            sum += next[i];
        }
        for (int i = 0; i < n; i++) {
            next[i] -= sum * pi[i];
            before += v[i] * v[i] / pi[i];
            after += next[i] * next[i] / pi[i];
        }
        factor = sqrt(after / before);
        for (int i = 0; i < n; i++) {
            v[i] = next[i] / sqrt(after);
        }
    }
    return factor;
}

int markov_run(Rng *r, const double *p, int n, int start, long steps, double *time)
{
    if (n < 1 || n > MARKOV_MAX || start < 0 || start >= n || steps < 1) {
        return -1;
    }
    for (int j = 0; time && j < n; j++) {
        time[j] = 0;
    }
    int state = start;
    for (long s = 0; s < steps; s++) {
        double u = rng_uniform(r);
        const double *row = p + state * n;
        int j = 0;
        while (j < n - 1 && u >= row[j]) {
            u -= row[j++];
        }
        state = j;
        if (time) {
            time[state] += 1.0 / steps;
        }
    }
    return state;
}
