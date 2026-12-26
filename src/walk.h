/* Random steps, sample means and the law of large numbers. Theory: docs/theory/01-law-of-large-numbers.md. */
#ifndef WALK_H
#define WALK_H

#include <stdint.h>

/* The kinds of step drawn by step_draw. */
enum { STEP_SIGN = 0, STEP_UNIFORM = 1, STEP_EXPONENTIAL = 2 };

/* The state of the xoshiro256** generator. */
typedef struct {
    uint64_t s[4];
} Rng;

/* What lln_deviation measures over its replications. */
typedef struct {
    double msd;  /* mean of (sample mean - mu)^2 */
    double freq; /* fraction of replications with |sample mean - mu| >= eps */
} Deviation;

/* Fill the state from seed with splitmix64. */
void rng_seed(Rng *r, uint64_t seed);

/* The next 64-bit output of xoshiro256**. */
uint64_t rng_next(Rng *r);

/* A uniform number in [0, 1): the top 53 bits of rng_next times 2^-53. */
double rng_uniform(Rng *r);

/* One step: +1 or -1 with probability 1/2 (STEP_SIGN), uniform on [0, 1) (STEP_UNIFORM) or
 * exponential with rate 1 (STEP_EXPONENTIAL). */
double step_draw(Rng *r, int kind);

/* The mean of n steps of the given kind. */
double sample_mean(Rng *r, int kind, long n);

/* The Kolmogorov-Smirnov distance between n uniform numbers and the uniform distribution on [0, 1).
 * Returns -1 when n < 1 or memory runs out. */
double ks_uniform(Rng *r, long n);

/* Over reps replications of sample_mean(r, kind, n), the mean squared deviation from mu and the
 * frequency of deviations of at least eps. Returns 0, or -1 when an argument is out of range. */
int lln_deviation(Rng *r, int kind, long n, int reps, double mu, double eps, Deviation *out);

#endif
