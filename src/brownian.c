/* Brownian motion on a mesh and its variation. Theory: docs/theory/06-brownian-motion.md. */
#include "brownian.h"

#include <math.h>

/* S14 */
double normal_draw(Rng *r)
{
    const double two_pi = 6.28318530717958648;
    double radius = sqrt(-2 * log1p(-rng_uniform(r))); /* finite, since the uniform number is < 1 */
    return radius * cos(two_pi * rng_uniform(r));
}

void brownian_path(Rng *r, double t, int n, double *b)
{
    double scale = sqrt(t / n);
    b[0] = 0;
    for (int k = 0; k < n; k++) {
        b[k + 1] = b[k] + scale * normal_draw(r);
    }
}

void brownian_refine(Rng *r, double t, int n, const double *b, double *fine)
{
    double scale = sqrt(t / n / 4);
    for (int k = 0; k < n; k++) {
        fine[2 * k] = b[k];
        fine[2 * k + 1] = (b[k] + b[k + 1]) / 2 + scale * normal_draw(r);
    }
    fine[2 * n] = b[n];
}

/* S15 */
double quadratic_variation(const double *b, long n)
{
    double sum = 0;
    for (long k = 0; k < n; k++) {
        double step = b[k + 1] - b[k];
        sum += step * step;
    }
    return sum;
}

/* S16 */
double total_variation(const double *b, long n)
{
    double sum = 0;
    for (long k = 0; k < n; k++) {
        sum += fabs(b[k + 1] - b[k]);
    }
    return sum;
}
