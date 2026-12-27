/* The gambler's ruin: a walk between two absorbing ends.
 * Theory: docs/theory/04-gamblers-ruin.md. */
#include "ruin.h"

#include <math.h>

/* S09: with L = ln(q / p) the formula is exp(iL) (exp((n - i)L) - 1) / (exp(nL) - 1); for L > 0
 * numerator and denominator are divided by exp(nL) so that nothing overflows. */
double ruin_probability(double p, int i, int n)
{
    double log_ratio = log((1 - p) / p);
    if (log_ratio == 0) {
        return 1 - (double)i / n;
    }
    if (log_ratio > 0) {
        return expm1(-(n - i) * log_ratio) / expm1(-n * log_ratio);
    }
    return exp(i * log_ratio) * expm1((n - i) * log_ratio) / expm1(n * log_ratio);
}

/* S10 */
double ruin_duration(double p, int i, int n)
{
    if (p == 0.5) {
        return (double)i * (n - i);
    }
    return (i - n * (1 - ruin_probability(p, i, n))) / (1 - 2 * p);
}

int ruin_simulate(Rng *r, double p, int i, int n, long games, RuinSample *out)
{
    if (!(p > 0 && p < 1) || i < 0 || i > n || n < 1 || games < 1) {
        return -1;
    }
    long ruined = 0;
    double sum = 0, sq = 0;
    for (long g = 0; g < games; g++) {
        int coins = i;
        double rounds = 0;
        while (coins > 0 && coins < n) {
            coins += rng_uniform(r) < p ? 1 : -1;
            rounds++;
        }
        ruined += coins == 0;
        sum += rounds;
        sq += rounds * rounds;
    }
    out->ruined = (double)ruined / games;
    out->steps = sum / games;
    out->variance = sq / games - out->steps * out->steps;
    return 0;
}
