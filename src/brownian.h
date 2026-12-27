/* Brownian motion on a mesh and its variation. A path of n steps on [0, t] is an array b[0..n] with
 * b[k] = B(k t / n). Theory: docs/theory/06-brownian-motion.md. */
#ifndef BROWNIAN_H
#define BROWNIAN_H

#include "walk.h"

/* One draw from the standard normal law (Box and Muller). */
double normal_draw(Rng *r);

/* Fill b[0..n] with a path on [0, t], made of independent normal increments. */
void brownian_path(Rng *r, double t, int n, double *b);

/* Halve the mesh: fine[0..2n] receives b[0..n] at its even places and new points between them, drawn
 * from the law of the path given b (Levy). fine and b must not overlap. */
void brownian_refine(Rng *r, double t, int n, const double *b, double *fine);

/* The sum of the squared steps of b[0..n]. */
double quadratic_variation(const double *b, long n);

/* The sum of the absolute steps of b[0..n]. */
double total_variation(const double *b, long n);

#endif
