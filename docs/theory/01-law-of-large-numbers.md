# 1. The law of large numbers

The average of many independent copies of a random quantity settles at its expectation. For the simple random walk $S_n = X_1 + \dots + X_n$ with steps $\pm 1$ this says $S_n/n \to 0$: the walk wanders, but slower than linearly. The program checks how fast the averages settle (like $1/\sqrt{n}$) and the bound that turns this into the weak law. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S01 — Uniform random numbers

**Statement.** The generator (xoshiro256\*\*, seeded through splitmix64) produces numbers $U_1, U_2, \dots$ in $[0, 1)$ that behave as independent uniform draws: in particular $\bar U_n \to 1/2$ with $\sqrt{n}(\bar U_n - 1/2) \approx N(0, 1/12)$, and the Kolmogorov–Smirnov distance between their empirical distribution function $F_n$ and the uniform one,

$$D_n = \sup_{0 \le x \le 1} \lvert F_n(x) - x \rvert ,$$

satisfies Kolmogorov's limit law $P(\sqrt{n} D_n \le t) \to K(t) = 1 - 2\sum_{k \ge 1} (-1)^{k-1} e^{-2k^2 t^2}$, whose 99 % quantile is $1.628$.

![Histogram of uniform numbers](figures/uniform.svg)

*Figure: counts of 100 000 numbers in 20 equal bins of $[0, 1)$ (dots) with the expected count 5000 and the band of two binomial standard deviations, $\pm 2\sqrt{5000 \cdot 0.95}$ around it (lines).*

**Assumptions and where they break.** A pseudo-random generator is deterministic; "behaves as" means it passes statistical tests at the sample sizes used here. xoshiro256\*\* has period $2^{256} - 1$ and passes the BigCrush battery (Blackman and Vigna, *ACM Transactions on Mathematical Software* 47 (2021)). The top 53 bits of each 64-bit output are used, so the numbers are multiples of $2^{-53}$ and 0 can occur but 1 cannot.

**Proof outline.** For independent uniform draws $\mathrm{E}\,U = 1/2$ and $\mathrm{Var}\,U = 1/12$, and the central limit theorem gives the band for $\bar U_n$; the sample variance has relative standard deviation $\sqrt{(\kappa - 1)/n}$ with $\kappa = 9/5$. Kolmogorov (1933) proved the limit law of $\sqrt{n} D_n$ for any continuous distribution; see Durrett, *Probability: Theory and Examples*, 5th ed., section 8.6, or van der Vaart, *Asymptotic Statistics*, chapter 19. The test here checks the generator, not the theorem: a generator with a bias of order $1/\sqrt{n}$ or larger in its distribution would fail.

**Code.** `rng_seed` in `src/walk.c` fills the state from a 64-bit seed with splitmix64; `rng_next` is one step of xoshiro256\*\*; `rng_uniform` turns the top 53 bits into a number in $[0, 1)$; `ks_uniform` draws $n$ numbers, sorts them and returns $D_n$.

**Numerical check.** `test_uniform_moments` (the mean and variance of a million numbers are within $4\sigma/\sqrt{n}$ of $1/2$ and within a relative $4\sqrt{(\kappa - 1)/n}$ of $1/12$) and `test_kolmogorov_smirnov_distance` ($\sqrt{n} D_n < 1.628$ for $n = 10^5$ and three seeds).

## S02 — The mean-square deviation $\sigma^2/n$

**Statement.** If $X_1, \dots, X_n$ are independent with mean $\mu$ and variance $\sigma^2$, then

$$\mathrm{E}\big(\bar X_n - \mu\big)^2 = \mathrm{Var}\,\bar X_n = \frac{\sigma^2}{n},$$

so the root-mean-square deviation of the sample mean is $\sigma/\sqrt{n}$: a hundred times more data make the mean ten times more precise. Its estimate from $R$ independent replications, $D_n = \frac{1}{R}\sum (\bar X_n - \mu)^2$, has $\mathrm{E}\,D_n = \sigma^2/n$ and relative standard deviation $\sqrt{(\kappa_n - 1)/R}$ with $\kappa_n = 3 + (\kappa - 3)/n$.

![Root-mean-square deviation against n](figures/deviation.svg)

*Figure: $\log_{10}\sqrt{D_n}$ against $\log_{10} n$ for the sign, uniform and exponential steps ($R = 2000$, dots), with the lines $\log_{10}(\sigma/\sqrt{n})$ of slope $-1/2$. The sign and exponential steps both have $\sigma = 1$, so their dots and lines lie on top of each other.*

![Running means of random walks](figures/paths.svg)

*Figure: the running mean $S_n/n$ of five simple random walks against $\log_{10} n$, with the envelope $\pm 3/\sqrt{n}$. Each path settles towards 0 (the strong law) inside a band that narrows like $1/\sqrt{n}$.*

**Assumptions and where they break.** Finite variance and uncorrelated steps are enough for the identity; independence is used for the variance of $D_n$. With infinite variance (a Cauchy step) the sample mean does not settle at all; with positively correlated steps it settles more slowly.

**Proof outline.** $\bar X_n - \mu = \frac{1}{n}\sum_i (X_i - \mu)$, and $\mathrm{E}(X_i - \mu)(X_j - \mu) = 0$ for $i \ne j$, so $\mathrm{E}(\bar X_n - \mu)^2 = \frac{1}{n^2}\sum_i \mathrm{E}(X_i - \mu)^2 = \sigma^2/n$. The fourth central moment of a sum of independent terms gives $\mathrm{E}(\bar X_n - \mu)^4 = \frac{\sigma^4}{n^2}\big(3 + \frac{\kappa - 3}{n}\big)$, hence the variance of $(\bar X_n - \mu)^2$ is $\frac{\sigma^4}{n^2}(\kappa_n - 1)$ and that of $D_n$ is $R$ times smaller. See Feller, *An Introduction to Probability Theory and Its Applications*, vol. I, chapter IX.

**Code.** `step_draw` in `src/walk.c` draws one step (sign, uniform, or exponential by inversion $-\ln(1 - U)$); `sample_mean` averages $n$ steps; `lln_deviation` repeats `sample_mean` $R$ times and returns $D_n$ and the frequency of large deviations (S03).

**Numerical check.** `test_deviation_shrinks_like_one_over_root_n` ($n D_n/\sigma^2$ is within $1 \pm 4\sqrt{(\kappa_n - 1)/R}$ for the three steps and $n = 10, 100, 1000, 10\,000$) and `test_deviation_slope_is_minus_one_half` (the least-squares slope of $\log_{10}\sqrt{D_n}$ against $\log_{10} n$ is within 0.03 of $-1/2$ for each step).

## S03 — Chebyshev's inequality and the weak law

**Statement.** For every $\varepsilon > 0$,

$$P\big(\lvert \bar X_n - \mu \rvert \ge \varepsilon\big) \le \frac{\sigma^2}{n \varepsilon^2} \xrightarrow[n \to \infty]{} 0 ,$$

which is the weak law of large numbers: $\bar X_n \to \mu$ in probability.

![Frequency of large deviations against n](figures/chebyshev.svg)

*Figure: the frequency of $\lvert S_n/n \rvert \ge 0.1$ over $R = 2000$ simple random walks (dots) against $\log_{10} n$, Chebyshev's bound $\min(1, 100/n)$ and the normal approximation $2(1 - \Phi(0.1\sqrt{n}))$ (lines). The bound holds everywhere and is far from tight: the true probability falls like $e^{-n\varepsilon^2/2}$, not like $1/n$.*

**Assumptions and where they break.** Finite variance. The bound is universal and therefore crude; the central limit theorem and large-deviation bounds (Hoeffding, Chernoff) give the actual size for bounded steps.

**Proof outline.** Markov's inequality applied to $(\bar X_n - \mu)^2$: $P(\lvert \bar X_n - \mu \rvert \ge \varepsilon) = P\big((\bar X_n - \mu)^2 \ge \varepsilon^2\big) \le \mathrm{E}(\bar X_n - \mu)^2/\varepsilon^2 = \sigma^2/(n\varepsilon^2)$ by S02. See Durrett, *Probability: Theory and Examples*, 5th ed., theorem 2.2.3.

**Code.** `lln_deviation` in `src/walk.c` counts the replications with $\lvert \bar X_n - \mu \rvert \ge \varepsilon$.

**Numerical check.** `test_chebyshev_bound_and_weak_law`: for the sign step with $\varepsilon = 0.1$ and $n = 100, 1000, 10\,000$ the frequency is below $\sigma^2/(n\varepsilon^2)$, does not increase with $n$, and is at most 0.001 at $n = 10\,000$.
