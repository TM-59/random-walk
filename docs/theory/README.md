# Theory handbook

Why the program is correct, from the repository alone: every theorem the code relies on, each stated in Markdown **with a figure**, its assumptions, a proof outline or a reference, the place in the code that implements it, and the test that checks it numerically within a stated tolerance.

- Conventions: $X_1, X_2, \dots$ are independent copies of a step $X$ with mean $\mu$, variance $\sigma^2$ and kurtosis $\kappa = \mathrm{E}(X - \mu)^4/\sigma^4$; $\bar X_n = (X_1 + \dots + X_n)/n$. The three steps are the sign step $\pm 1$ with probability $1/2$ each ($\mu = 0$, $\sigma^2 = 1$, $\kappa = 1$: $n \bar X_n$ is the simple random walk), the uniform step on $[0, 1)$ ($\mu = 1/2$, $\sigma^2 = 1/12$, $\kappa = 9/5$) and the exponential step with rate 1 ($\mu = 1$, $\sigma^2 = 1$, $\kappa = 9$).
- Every random number comes from a seeded generator, so every run, figure and number is reproducible.
- Figures and the numbers quoted in the text are produced by the code itself: `make theory-figs` rewrites [figures/](figures/) and [figures/values.md](figures/values.md).
- `make theory-check` fails when a statement has no figure, a link or figure is broken, a referenced function or test no longer exists, or a public function is missing from the tables below.

## Pages

1. [The law of large numbers](01-law-of-large-numbers.md) — the uniform generator and the Kolmogorov–Smirnov test, the mean-square deviation $\sigma^2/n$, Chebyshev's inequality and the weak law

## How the pieces depend on each other

```mermaid
flowchart TD
    S01["S01 the generator gives independent uniform numbers"] --> S02["S02 mean-square deviation of the sample mean is sigma^2 / n"]
    S02 --> S03["S03 Chebyshev: P(|mean - mu| >= eps) <= sigma^2 / (n eps^2) -> 0"]
```

## Coverage: statement → page → figure → code → test

| ID | Statement | Page | Figure | Code | Test |
|---|---|---|---|---|---|
| S01 | The generator's numbers behave as independent uniform draws on $[0, 1)$: their mean and variance are $1/2$ and $1/12$ within the central-limit band, and the Kolmogorov–Smirnov distance $D_n$ satisfies $\sqrt{n} D_n < 1.628$, the 1 % critical value of Kolmogorov's limit law | [1](01-law-of-large-numbers.md) | `figures/uniform.svg` | `src/walk.c#rng_seed`, `src/walk.c#rng_next`, `src/walk.c#rng_uniform`, `src/walk.c#ks_uniform` | `tests/test_walk.c#test_uniform_moments`, `tests/test_walk.c#test_kolmogorov_smirnov_distance` |
| S02 | $\mathrm{E}(\bar X_n - \mu)^2 = \sigma^2/n$: the root-mean-square deviation of the sample mean shrinks like $\sigma/\sqrt{n}$ | [1](01-law-of-large-numbers.md) | `figures/deviation.svg`, `figures/paths.svg` | `src/walk.c#step_draw`, `src/walk.c#sample_mean`, `src/walk.c#lln_deviation` | `tests/test_walk.c#test_deviation_shrinks_like_one_over_root_n`, `tests/test_walk.c#test_deviation_slope_is_minus_one_half` |
| S03 | Chebyshev: $P(\lvert \bar X_n - \mu \rvert \ge \varepsilon) \le \sigma^2/(n \varepsilon^2)$, so the probability tends to 0 for every $\varepsilon > 0$ (the weak law of large numbers) | [1](01-law-of-large-numbers.md) | `figures/chebyshev.svg` | `src/walk.c#lln_deviation` | `tests/test_walk.c#test_chebyshev_bound_and_weak_law` |

## Checks and tolerances

Each sample is a run of the seeded generator. For S02 and S03 the deviation of $\bar X_n$ is measured over $R = 2000$ independent replications: $D_n = \frac{1}{R}\sum_{\text{rep}} (\bar X_n - \mu)^2$ and the frequency $F_n$ of $\lvert \bar X_n - \mu \rvert \ge \varepsilon$. The confidence band for $n D_n/\sigma^2$ is $1 \pm 4\sqrt{(\kappa_n - 1)/R}$ with $\kappa_n = 3 + (\kappa - 3)/n$ the kurtosis of $\bar X_n$ (four standard deviations of the mean of $R$ copies of $n(\bar X_n - \mu)^2/\sigma^2$).

| Test | What is compared | Tolerance |
|---|---|---|
| `test_uniform_moments` | mean and variance of a million uniform numbers against $1/2$ and $1/12$; all numbers in $[0, 1)$ | $4\sigma/\sqrt{n}$ (absolute) for the mean; $4\sqrt{(\kappa - 1)/n}$ (relative) for the variance |
| `test_kolmogorov_smirnov_distance` | $\sqrt{n} D_n$ of $n = 10^5$ uniform numbers, for 3 seeds | $< 1.628$ |
| `test_deviation_shrinks_like_one_over_root_n` | $n D_n/\sigma^2$ for the three steps and $n = 10, 100, 1000, 10\,000$ | within the band $1 \pm 4\sqrt{(\kappa_n - 1)/R}$ |
| `test_deviation_slope_is_minus_one_half` | least-squares slope of $\log_{10}\sqrt{D_n}$ against $\log_{10} n$ over the four $n$, for the three steps | within 0.03 of $-1/2$ |
| `test_chebyshev_bound_and_weak_law` | sign step, $\varepsilon = 0.1$, $n = 100, 1000, 10\,000$: $F_n$ against $\sigma^2/(n\varepsilon^2)$; $F_n$ does not increase with $n$; $F_{10\,000}$ | $F_n \le$ bound; non-increasing; $\le 0.001$ |

## Public functions that state no law

These are plumbing; they appear here so that the check can tell "not a law" from "forgotten".

| Function | What it is |
|---|---|
| `src/svg.c#svg_plot` | writes the line and point charts of this handbook (`make theory-figs`) |
