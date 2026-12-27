# 3. Recurrence of random walks

Does a walk that steps to a random neighbour of the integer lattice find its way back to where it started? Pólya (1921): surely on a line and in the plane, but only with probability 0.3405 in space. The chance is computed here in three ways that share no formula: from the exact step-by-step probabilities, from an integral, and by letting walks run. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S06 — Visits and first returns

**Statement.** Let $u_k$ be the probability that the simple random walk is at the origin at step $2k$ (it cannot be there at an odd step), and $f_k$ the probability that it returns there *for the first time* at step $2k$. Then

$$u_n = \sum_{k=1}^{n} f_k\,u_{n-k}, \qquad u_0 = 1, \qquad F = \sum_{k \ge 1} f_k = 1 - \frac{1}{U}, \qquad U = \sum_{k \ge 0} u_k .$$

$F$ is the probability of ever returning and $U$ the expected number of visits, so the walk returns surely exactly when $U = \infty$. In one, two and three dimensions

$$u_n = \frac{1}{4^n}\binom{2n}{n}, \qquad u_n = \left[\frac{1}{4^n}\binom{2n}{n}\right]^2, \qquad u_n = \frac{1}{4^n}\binom{2n}{n}\sum_{j+k \le n}\left[\frac{n!}{3^n\,j!\,k!\,(n-j-k)!}\right]^2 .$$

![Probability of a return within a number of steps](figures/polya-returned.svg)

*Figure: probability of a return within $2n$ steps against $\log_{10} 2n$, exact (lines) and as the share of simulated walks (dots).*

**Assumptions and where they break.** Steps to the $2d$ nearest neighbours with equal probability, independent of each other. The equation between $u$ and $f$ holds for every walk that starts afresh at each return.

**Proof outline.** Split the event "at the origin at step $2n$" by the time $2k$ of the first return. Multiplying by $s^n$ and adding up turns the convolution into $U(s) = 1 + F(s)U(s)$; let $s \to 1$. The formula in the plane follows from turning the lattice by 45 degrees, which makes the two coordinates independent walks on a line. See Feller, *An Introduction to Probability Theory and Its Applications*, vol. I, chapter XIII, and Durrett, *Probability: Theory and Examples*, 5th ed., section 5.4.

**Code.** `polya_occupation` in `src/polya.c` evaluates $u_n$ from logarithms of factorials; `polya_first_return` solves the first equation for $f_n$ one $n$ after the other.

**Numerical check.** `test_occupation_and_first_return_by_enumeration`: up to 12 steps and in all three dimensions, $u$ and $f$ equal the probabilities found by moving the whole distribution over the lattice step by step, once freely and once with the walk removed at its first return, within $1 \times 10^{-14}$.

## S07 — One and two dimensions: the walk returns surely

**Statement.** In one dimension $\sum_{k \le n} u_k = (2n+1)\,u_n \approx 2\sqrt{n/\pi}$ and the probability of no return within $2n$ steps is exactly $u_n \approx 1/\sqrt{\pi n}$. In two dimensions $u_n \approx 1/(\pi n)$, so the expected number of visits grows by $\ln 2/\pi = 0.2206$ whenever the time doubles. Both sums diverge: the walk is recurrent.

![Expected number of visits](figures/polya-visits.svg)

*Figure: expected number of visits within $2n$ steps against $\log_{10} 2n$. One dimension leaves the picture, two dimensions climb along a straight line for ever, three dimensions level off at 1.516.*

**Assumptions and where they break.** The return is certain but not soon: its expected time is infinite in both cases, and in the plane the chance of no return falls only like $\pi/\ln n$.

**Proof outline.** Both identities in one dimension follow by induction from $u_n = u_{n-1}(2n-1)/(2n)$; Stirling's formula gives $u_n = (1 - 1/(8n) + \dots)/\sqrt{\pi n}$, and its square the plane. See Feller, vol. I, chapter III, for the return on a line.

**Code.** `polya_occupation` and `polya_first_return` as in S06.

**Numerical check.** `test_one_dimension_returns_surely` at $n = 500$: the two identities within $1 \times 10^{-12}$ and $1 \times 10^{-10}$, and $u_n\sqrt{\pi n} = 1$ within $1/n$. `test_two_dimensions_visits_grow_like_the_logarithm`: the visits between $n = 500$ and 1000 against $\ln 2/\pi$ within a relative $1/n$; the next terms of $u_n$ and of the harmonic sum contribute $0.54/n$.

## S08 — Three dimensions: a return with probability 0.3405

**Statement.**

$$U = \int_0^\infty \left[e^{-t/3}I_0(t/3)\right]^3\mathrm{d}t = \frac{\sqrt{6}}{32\pi^3}\,\Gamma\!\left(\tfrac{1}{24}\right)\Gamma\!\left(\tfrac{5}{24}\right)\Gamma\!\left(\tfrac{7}{24}\right)\Gamma\!\left(\tfrac{11}{24}\right) = 1.516386\dots, \qquad F = 1 - \frac1U = 0.340537\dots$$

![Return probability in three dimensions](figures/polya-3d.svg)

*Figure: probability of a return within $2n$ steps in three dimensions against $1/\sqrt{n}$: exact (line), simulated (dots), and the limit 0.3405 at the left edge (grey). In this scale the approach to the limit is a straight line.*

**Assumptions and where they break.** The number belongs to the simple cubic lattice; other lattices in space have other values, all below 1. Simulated walks have to be stopped: after $2n$ steps the missing probability is about $(1 - F)^2 \cdot 4(3/4\pi)^{3/2}/\sqrt{n}$, still 0.009 after 1000 steps, so a simulation is compared with the probability for its own length and not with the limit.

**Proof outline.** Let the walk step at the times of a Poisson process of rate 1. Its three coordinates are then independent and each is at 0 at time $t$ with probability $e^{-t/3}I_0(t/3)$; the expected time spent at the origin is $U$. The integrand falls like $(3/2\pi t)^{3/2}$, so $U$ is finite. The closed form is due to Watson (1939) and Glasser and Zucker (1977).

**Code.** `polya_visits` in `src/polya.c` integrates by Simpson's rule over $0 < t < 1$ and, with $t = 1/v^2$, over $0 < v < 1$, where the integrand is smooth; $e^{-x}I_0(x)$ is the mean of $e^{x(\cos\theta - 1)}$ over $\theta$ for small $x$ and its asymptotic series for large $x$. `polya_returns` lets walks run until they return or their time is up.

**Numerical check.** `test_three_dimensions_visits_against_the_closed_form`: the integral against the product of gamma functions within $1 \times 10^{-9}$, and $F$ against 0.340537 within $2 \times 10^{-6}$ (its last digit). `test_three_dimensions_return_probability_from_the_series`: $U$ from 500 exact terms plus the tail $4(3/4\pi)^{3/2}/\sqrt{n + 1/2}$ gives $F$ within $1 \times 10^{-4}$; the tail is 0.02 and its relative error of order $1/n$. `test_simulated_walks_return_as_often_as_predicted`: the share of walks that return within 1000 steps (20 000 walks on a line and in the plane, 200 000 in space) is within 4 standard errors of the exact probability. `test_simulated_returns_are_unbiased`: over 100 other seeds the standard scores have mean 0 within $4/\sqrt{100}$ and variance 1 within $4\sqrt{2/100}$.

## References

- G. Pólya, "Über eine Aufgabe der Wahrscheinlichkeitsrechnung betreffend die Irrfahrt im Straßennetz", *Mathematische Annalen* 84 (1921) 149–160.
- G. N. Watson, "Three triple integrals", *Quarterly Journal of Mathematics* 10 (1939) 266–276.
- M. L. Glasser and I. J. Zucker, "Extended Watson integrals for the cubic lattices", *Proceedings of the National Academy of Sciences* 74 (1977) 1800–1801.
- W. Feller, *An Introduction to Probability Theory and Its Applications*, vol. I, 3rd ed., Wiley 1968, chapters III and XIII.
