/* Stub: every value is missing until the model is written. */
#include "ruin.h"

#include <math.h>

double ruin_probability(double p, int i, int n)
{
    (void)p, (void)i, (void)n;
    return NAN;
}

double ruin_duration(double p, int i, int n)
{
    (void)p, (void)i, (void)n;
    return NAN;
}

int ruin_simulate(Rng *r, double p, int i, int n, long games, RuinSample *out)
{
    (void)r, (void)p, (void)i, (void)n, (void)games;
    out->ruined = out->steps = out->variance = NAN;
    return -1;
}
