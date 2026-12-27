# 2. The central limit theorem

The law of large numbers says that the mean settles; the central limit theorem says how its error is distributed. Whatever the step looks like, the sum of many of them, measured in units of its own standard deviation, follows the normal curve. Steps, means and variances are those of [page 1](01-law-of-large-numbers.md). Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S04 — Standardised sums tend to the normal distribution

**Statement.** (Lindeberg and Lévy) If $X_1, X_2, \dots$ are independent copies of a step with mean $\mu$ and finite variance $\sigma^2 > 0$, then for $S_n = X_1 + \dots + X_n$ and every real $z$

$$Z_n = \frac{S_n - n\mu}{\sigma\sqrt{n}}, \qquad P(Z_n \le z) \xrightarrow[n \to \infty]{} \Phi(z) = \frac{1}{\sqrt{2\pi}}\int_{-\infty}^z e^{-t^2/2}\,\mathrm{d}t .$$

![Distribution of standardised sums of the exponential step](figures/clt-cdf.svg)

*Figure: the empirical distribution function of 2000 standardised sums of $n = 1$, 4 and 1000 exponential steps, and the normal one. A single step cannot be smaller than $-1$; a sum of 1000 cannot be told from the normal curve by eye.*

![Kolmogorov-Smirnov statistic against n](figures/clt-ks.svg)

*Figure: $\sqrt{R}\,D$ for the three steps against $\log_{10} n$, $D$ the Kolmogorov–Smirnov distance between $R = 2000$ standardised sums and the normal law. Above the dashed level of 1.628 the hypothesis "normal" is rejected at the 1 % level.*

**Assumptions and where they break.** Independence and a finite variance. Sums of Cauchy steps do not get closer to a normal law for any $n$. For every fixed $n$ the sum of these steps is *not* normal: a test with enough replications rejects it, so "passes the test" depends on $R$ as well as on $n$ (S05 gives the exchange rate).

**Proof outline.** The characteristic function of $Z_n$ is $\varphi(t/(\sigma\sqrt{n}))^n$ with $\varphi(s) = \mathrm{E}\,e^{is(X - \mu)} = 1 - \sigma^2s^2/2 + o(s^2)$, so it tends to $e^{-t^2/2}$, the characteristic function of the normal law; Lévy's continuity theorem turns this into convergence of the distribution functions. See Durrett, *Probability: Theory and Examples*, 5th ed., theorem 3.4.1.

**Code.** `clt_sample` in `src/clt.c` draws standardised sums from the steps of `src/walk.c`; `ks_normal` sorts them and returns the largest distance between their distribution function and `normal_cdf`.

**Numerical check.** `test_sums_pass_the_normality_test_as_n_grows`: for each step, $\sqrt{R}\,D$ with $R = 2000$ is above 1.628 for $n = 1$ and below it for $n = 10\,000$. The remaining distance at $n = 10\,000$, at most 0.004 by S05, moves $\sqrt{R}\,D$ by at most 0.18 and raises the chance of a false alarm from 1 % to at most 2.4 %. `test_standardised_sums_have_mean_zero_and_variance_one`: over 40 seeds (80 000 sums of 100 steps) the mean is within $4/\sqrt{N}$ of 0 and the variance within $4\sqrt{(\kappa_n - 1)/N}$ of 1. `test_normal_distribution_function` compares $\Phi$ with tabulated quantiles.

## S05 — How fast: the Berry–Esseen bound

**Statement.** (Berry 1941, Esseen 1942) With $\rho = \mathrm{E}\lvert X - \mu \rvert^3 < \infty$,

$$d_n = \sup_z \lvert P(Z_n \le z) - \Phi(z) \rvert \le \frac{C\rho}{\sigma^3\sqrt{n}}, \qquad C = 0.4748 .$$

The rate $1/\sqrt{n}$ is attained. For the sign step $\sqrt{n}\,d_n \to 1/\sqrt{2\pi} = 0.3989$, half the jump of the lattice distribution at 0; for the exponential step, which has a density and the skewness $\gamma = 2$, $\sqrt{n}\,d_n \to \gamma/(6\sqrt{2\pi}) = 0.1330$.

![Exact distance from the normal law against n](figures/clt-distance.svg)

*Figure: $\log_{10} d_n$ of the sign and exponential steps from the exact distribution of the sum (dots) and the lines $0.3989/\sqrt{n}$ and $0.1330/\sqrt{n}$. The dots of the sign step are at even $n$.*

**Assumptions and where they break.** A finite third moment. The constant 0.4748 is the one proved by Shevtsova (2011); the best possible constant is at least 0.4097. For the symmetric uniform step $\gamma = 0$ and there is no lattice, and $d_n$ falls faster, like $1/n$.

**Proof outline.** Esseen's smoothing inequality bounds the distance of two distribution functions by an integral over the difference of their characteristic functions, which a third-order expansion makes $O(1/\sqrt{n})$. The limits come from the next term, $P(Z_n \le z) - \Phi(z) \approx \gamma(1 - z^2)e^{-z^2/2}/(6\sqrt{2\pi n})$, largest at $z = 0$; for the sign step $\gamma = 0$ and what remains is half the jump $P(S_n = 0) \approx \sqrt{2/(\pi n)}$ at even $n$. See Feller, *An Introduction to Probability Theory and Its Applications*, vol. II, chapter XVI.

**Code.** `clt_distance` in `src/clt.c` uses no random numbers: for the sign step it adds up binomial probabilities and compares both sides of every jump with $\Phi$; for the exponential step it evaluates $P(S_n \le x) = 1 - e^{-x}\sum_{k<n} x^k/k!$ on a grid of $z$ with spacing 0.01.

**Numerical check.** `test_exact_distance_for_few_steps`: $d_1$ and $d_2$ by hand, to $1 \times 10^{-12}$. `test_distance_falls_like_one_over_root_n`: $\sqrt{n}\,d_n$ at $n = 10\,000$ against the two limits, within a relative $1 \times 10^{-4}$ and $1 \times 10^{-3}$; the next terms are of relative order $1/(4n)$ and $1/n$, and the grid misses the maximum by at most a relative $(0.005)^2 \cdot 3/2 = 4 \times 10^{-5}$. `test_berry_esseen_bound`: the bound for every $n \le 300$. `test_sampled_distance_follows_the_exact_one`: the sampled $D$ of S04 is within $1.950/\sqrt{R}$ of $d_n$ for $n = 1, 4, 16, 64$, because the empirical distribution function stays that close to the true one except in 0.1 % of the runs.

## References

- R. Durrett, *Probability: Theory and Examples*, 5th ed., Cambridge University Press 2019, chapter 3.
- W. Feller, *An Introduction to Probability Theory and Its Applications*, vol. II, 2nd ed., Wiley 1971, chapter XVI.
- I. Shevtsova, "On the absolute constants in the Berry–Esseen type inequalities for identically distributed summands", [arXiv:1111.6554](https://arxiv.org/abs/1111.6554) (2011).
