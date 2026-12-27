/* Returns of the simple random walk on the integer lattice in one, two and three dimensions.
 * Theory: docs/theory/03-recurrence.md. */
#include "polya.h"

#include <math.h>

static const double PI = 3.14159265358979324;

/* S06 */
int polya_occupation(int dim, int n, double *u)
{
    if (dim < 1 || dim > 3 || n < 0) {
        return -1;
    }
    for (int m = 0; m <= n; m++) {
        double line = exp(lgamma(2.0 * m + 1) - 2 * lgamma(m + 1.0) - 2 * m * log(2.0)), sum = 0;
        if (dim == 3) {
            /* probabilities of the splits of m steps over the three axes, squared */
            double first = lgamma(m + 1.0) - m * log(3.0);
            for (int j = 0; j <= m; j++) {
                double w = exp(first - lgamma(j + 1.0) - lgamma(m - j + 1.0));
                for (int k = 0; k <= m - j; k++) {
                    sum += w * w;
                    w *= (m - j - k) / (k + 1.0);
                }
            }
        }
        u[m] = dim == 1 ? line : dim == 2 ? line * line : line * sum;
    }
    return 0;
}

/* S06: u[m] = f[1] u[m - 1] + ... + f[m] u[0], solved for f[m]. */
void polya_first_return(const double *u, int n, double *f)
{
    f[0] = 0;
    for (int m = 1; m <= n; m++) {
        f[m] = u[m];
        for (int k = 1; k < m; k++) {
            f[m] -= f[k] * u[m - k];
        }
    }
}

/* exp(-x) I0(x) for x >= 0 */
static double scaled_bessel(double x)
{
    if (x > 40) {
        double term = 1, sum = 1;
        for (int k = 1; k < 20; k++) {
            term *= (2 * k - 1.0) * (2 * k - 1.0) / (8 * k * x);
            sum += term;
        }
        return sum / sqrt(2 * PI * x);
    }
    enum { POINTS = 64 }; /* the trapezoidal rule converges exponentially on a full period */
    double sum = 0;
    for (int i = 0; i < POINTS; i++) {
        sum += exp(x * (cos((i + 0.5) * PI / POINTS) - 1));
    }
    return sum / POINTS;
}

/* S08: the integrand after t = 1 / v^2, with its limit at v = 0 */
static double far_part(double v)
{
    double b = v > 0 ? scaled_bessel(1 / (3 * v * v)) / v : sqrt(3 / (2 * PI));
    return 2 * b * b * b;
}

double polya_visits(void)
{
    enum { CELLS = 2000 };
    double h = 1.0 / CELLS, sum = 0;
    for (int i = 0; i <= CELLS; i++) {
        double b = scaled_bessel(i * h / 3);
        sum += (i == 0 || i == CELLS ? 1 : i % 2 ? 4 : 2) * (b * b * b + far_part(i * h));
    }
    return sum * h / 3;
}

long polya_returns(Rng *r, int dim, int steps, long walks)
{
    if (dim < 1 || dim > 3 || steps < 1 || walks < 1) {
        return -1;
    }
    long returned = 0;
    for (long w = 0; w < walks; w++) {
        int x[3] = {0, 0, 0};
        for (int s = 0; s < steps; s++) {
            /* one of the 2 dim directions; the bias of the multiplication is below 2^-50 */
            int way = (int)(rng_uniform(r) * (2 * dim));
            x[way / 2] += way % 2 ? 1 : -1;
            if (x[0] == 0 && x[1] == 0 && x[2] == 0) {
                returned++;
                break;
            }
        }
    }
    return returned;
}
