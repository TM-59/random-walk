# Theory handbook

Why the program is correct, from the repository alone: every theorem the code relies on, each stated in Markdown **with a figure**, its assumptions, a proof outline or a reference, the place in the code that implements it, and the test that checks it numerically within a stated tolerance.

- Conventions: $X_1, X_2, \dots$ are independent copies of a step $X$ with mean $\mu$, variance $\sigma^2$ and kurtosis $\kappa = \mathrm{E}(X - \mu)^4/\sigma^4$; $\bar X_n = (X_1 + \dots + X_n)/n$. The three steps are the sign step $\pm 1$ with probability $1/2$ each ($\mu = 0$, $\sigma^2 = 1$, $\kappa = 1$: $n \bar X_n$ is the simple random walk), the uniform step on $[0, 1)$ ($\mu = 1/2$, $\sigma^2 = 1/12$, $\kappa = 9/5$) and the exponential step with rate 1 ($\mu = 1$, $\sigma^2 = 1$, $\kappa = 9$).
- Every random number comes from a seeded generator, so every run, figure and number is reproducible.
- Figures and the numbers quoted in the text are produced by the code itself: `make theory-figs` rewrites [figures/](figures/) and [figures/values.md](figures/values.md).
- `make theory-check` fails when a statement has no figure, a link or figure is broken, a referenced function or test no longer exists, or a public function is missing from the tables below.

## Pages

1. [The law of large numbers](01-law-of-large-numbers.md) — the uniform generator and the Kolmogorov–Smirnov test, the mean-square deviation $\sigma^2/n$, Chebyshev's inequality and the weak law
2. [The central limit theorem](02-central-limit-theorem.md) — standardised sums against the normal law, the Kolmogorov–Smirnov test, the Berry–Esseen rate
3. [Recurrence of random walks](03-recurrence.md) — visits and first returns, sure return in one and two dimensions, the return probability 0.3405 in three
4. [The gambler's ruin](04-gamblers-ruin.md) — the probability of ruin and the length of the game
5. [The stationary distribution of a Markov chain](05-markov-chain.md) — the stationary distribution, the second eigenvalue as the rate of convergence, averages along one run
6. [Brownian motion and quadratic variation](06-brownian-motion.md) — paths on a mesh, the quadratic variation $t$, the infinite total variation

## How the pieces depend on each other

```mermaid
flowchart TD
    S01["S01 the generator gives independent uniform numbers"] --> S02["S02 mean-square deviation of the sample mean is sigma^2 / n"]
    S02 --> S03["S03 Chebyshev: P(|mean - mu| >= eps) <= sigma^2 / (n eps^2) -> 0"]
    S02 --> S04["S04 standardised sums tend to the normal law"]
    S04 --> S05["S05 Berry-Esseen: the distance is at most C rho / (sigma^3 sqrt n)"]
    S01 --> S06["S06 returns: F = 1 - 1 / U, U the expected number of visits"]
    S06 --> S07["S07 one and two dimensions: U is infinite, the walk returns surely"]
    S06 --> S08["S08 three dimensions: U = 1.5164, a return with probability 0.3405"]
    S01 --> S09["S09 gambler's ruin: h_i = ((q/p)^i - (q/p)^N) / (1 - (q/p)^N)"]
    S09 --> S10["S10 expected length of the game, i (N - i) when it is fair"]
    S01 --> S11["S11 one stationary distribution, pi P = pi"]
    S11 --> S12["S12 the distance from pi shrinks like lambda^t"]
    S12 --> S13["S13 averages along a run: variance times (1 + lambda) / (1 - lambda)"]
    S04 --> S14["S14 Brownian motion: independent normal increments, covariance min(s, t)"]
    S14 --> S15["S15 the squared steps add up to t on every path"]
    S15 --> S16["S16 the absolute steps add up to infinity"]
```

## Coverage: statement → page → figure → code → test

| ID | Statement | Page | Figure | Code | Test |
|---|---|---|---|---|---|
| S01 | The generator's numbers behave as independent uniform draws on $[0, 1)$: their mean and variance are $1/2$ and $1/12$ within the central-limit band, and the Kolmogorov–Smirnov distance $D_n$ satisfies $\sqrt{n} D_n < 1.628$, the 1 % critical value of Kolmogorov's limit law | [1](01-law-of-large-numbers.md) | `figures/uniform.svg` | `src/walk.c#rng_seed`, `src/walk.c#rng_next`, `src/walk.c#rng_uniform`, `src/walk.c#ks_uniform` | `tests/test_walk.c#test_uniform_moments`, `tests/test_walk.c#test_kolmogorov_smirnov_distance` |
| S02 | $\mathrm{E}(\bar X_n - \mu)^2 = \sigma^2/n$: the root-mean-square deviation of the sample mean shrinks like $\sigma/\sqrt{n}$ | [1](01-law-of-large-numbers.md) | `figures/deviation.svg`, `figures/paths.svg` | `src/walk.c#step_draw`, `src/walk.c#sample_mean`, `src/walk.c#lln_deviation` | `tests/test_walk.c#test_deviation_shrinks_like_one_over_root_n`, `tests/test_walk.c#test_deviation_slope_is_minus_one_half` |
| S03 | Chebyshev: $P(\lvert \bar X_n - \mu \rvert \ge \varepsilon) \le \sigma^2/(n \varepsilon^2)$, so the probability tends to 0 for every $\varepsilon > 0$ (the weak law of large numbers) | [1](01-law-of-large-numbers.md) | `figures/chebyshev.svg` | `src/walk.c#lln_deviation` | `tests/test_walk.c#test_chebyshev_bound_and_weak_law` |
| S04 | $P\big((S_n - n\mu)/(\sigma\sqrt{n}) \le z\big) \to \Phi(z)$: standardised sums of any step with finite variance pass a Kolmogorov–Smirnov test of normality once $n$ is large | [2](02-central-limit-theorem.md) | `figures/clt-cdf.svg`, `figures/clt-ks.svg` | `src/clt.c#clt_sample`, `src/clt.c#ks_normal`, `src/clt.c#normal_cdf` | `tests/test_clt.c#test_normal_distribution_function`, `tests/test_clt.c#test_sums_pass_the_normality_test_as_n_grows`, `tests/test_clt.c#test_standardised_sums_have_mean_zero_and_variance_one` |
| S05 | Berry–Esseen: $d_n = \sup_z \lvert P(Z_n \le z) - \Phi(z) \rvert \le 0.4748\,\rho/(\sigma^3\sqrt{n})$; $\sqrt{n}\,d_n$ tends to $1/\sqrt{2\pi}$ for the sign step and to $1/(3\sqrt{2\pi})$ for the exponential step | [2](02-central-limit-theorem.md) | `figures/clt-distance.svg` | `src/clt.c#clt_distance` | `tests/test_clt.c#test_exact_distance_for_few_steps`, `tests/test_clt.c#test_distance_falls_like_one_over_root_n`, `tests/test_clt.c#test_berry_esseen_bound`, `tests/test_clt.c#test_sampled_distance_follows_the_exact_one` |
| S06 | $u_n = \sum_{k=1}^n f_k u_{n-k}$ between the probabilities of being at the origin and of returning there for the first time; the walk returns with probability $1 - 1/\sum u_n$ | [3](03-recurrence.md) | `figures/polya-returned.svg` | `src/polya.c#polya_occupation`, `src/polya.c#polya_first_return` | `tests/test_polya.c#test_occupation_and_first_return_by_enumeration` |
| S07 | On a line and in the plane $\sum u_n$ diverges, like $2\sqrt{n/\pi}$ and $\ln n/\pi$: the simple random walk is recurrent | [3](03-recurrence.md) | `figures/polya-visits.svg` | `src/polya.c#polya_occupation`, `src/polya.c#polya_first_return` | `tests/test_polya.c#test_one_dimension_returns_surely`, `tests/test_polya.c#test_two_dimensions_visits_grow_like_the_logarithm` |
| S08 | In three dimensions $\sum u_n = 1.516386$ (Watson's integral): the walk is transient and returns with probability 0.340537 | [3](03-recurrence.md) | `figures/polya-3d.svg` | `src/polya.c#polya_visits`, `src/polya.c#polya_returns` | `tests/test_polya.c#test_three_dimensions_visits_against_the_closed_form`, `tests/test_polya.c#test_three_dimensions_return_probability_from_the_series`, `tests/test_polya.c#test_simulated_walks_return_as_often_as_predicted`, `tests/test_polya.c#test_simulated_returns_are_unbiased` |
| S09 | A player with $i$ of $N$ coins who wins each round with probability $p$ is ruined with probability $\frac{(q/p)^i - (q/p)^N}{1 - (q/p)^N}$, or $1 - i/N$ when $p = q$ | [4](04-gamblers-ruin.md) | `figures/ruin-probability.svg` | `src/ruin.c#ruin_probability`, `src/ruin.c#ruin_simulate` | `tests/test_ruin.c#test_closed_forms_solve_the_one_step_equations`, `tests/test_ruin.c#test_limits_of_the_ruin_probability`, `tests/test_ruin.c#test_simulated_ruin_within_the_confidence_interval`, `tests/test_ruin.c#test_simulated_ruin_is_unbiased` |
| S10 | The game lasts $\frac{i}{q-p} - \frac{N}{q-p}\frac{1-(q/p)^i}{1-(q/p)^N}$ rounds on average, or $i(N - i)$ when $p = q$ | [4](04-gamblers-ruin.md) | `figures/ruin-duration.svg` | `src/ruin.c#ruin_duration`, `src/ruin.c#ruin_simulate` | `tests/test_ruin.c#test_closed_forms_solve_the_one_step_equations`, `tests/test_ruin.c#test_simulated_duration_within_the_confidence_interval` |
| S11 | An irreducible finite chain has exactly one $\pi$ with $\pi P = \pi$: $(b, a)/(a+b)$ for two states, uniform on the ring, binomial for Ehrenfest's urn | [5](05-markov-chain.md) | `figures/markov-stationary.svg` | `src/markov.c#markov_stationary`, `src/markov.c#markov_step`, `src/markov.c#markov_run` | `tests/test_markov.c#test_stationary_distribution` |
| S12 | The distance from $\pi$ falls like $\lambda^t$, $\lambda$ the second largest modulus of an eigenvalue: 0.6, 0.8117 and 0.9 for the three chains | [5](05-markov-chain.md) | `figures/markov-rate.svg` | `src/markov.c#markov_second_eigenvalue`, `src/markov.c#markov_distance` | `tests/test_markov.c#test_second_eigenvalue`, `tests/test_markov.c#test_distance_shrinks_by_the_second_eigenvalue`, `tests/test_markov.c#test_empirical_distribution_converges_at_the_predicted_rate` |
| S13 | The time share of a state along one run has $n\,\mathrm{Var} \to \pi_0\pi_1(1+\lambda)/(1-\lambda)$ | [5](05-markov-chain.md) | `figures/markov-variance.svg` | `src/markov.c#markov_run` | `tests/test_markov.c#test_variance_of_the_time_average` |
| S14 | Brownian motion has independent increments $N(0, t - s)$ and covariance $\min(s, t)$; halving the mesh with normal midpoints of variance $h/4$ keeps this law | [6](06-brownian-motion.md) | `figures/brownian-refine.svg` | `src/brownian.c#normal_draw`, `src/brownian.c#brownian_path`, `src/brownian.c#brownian_refine` | `tests/test_brownian.c#test_normal_draws`, `tests/test_brownian.c#test_covariance_is_the_smaller_time` |
| S15 | $Q_n = \sum(\Delta B)^2 \to t$ with $\mathrm{E}(Q_n - t)^2 = 2t^2/n$ | [6](06-brownian-motion.md) | `figures/brownian-quadratic.svg` | `src/brownian.c#quadratic_variation` | `tests/test_brownian.c#test_quadratic_variation_at_a_fine_mesh`, `tests/test_brownian.c#test_quadratic_variation_error_falls_like_one_over_root_n` |
| S16 | $\sum\lvert\Delta B\rvert$ has mean $\sqrt{2nt/\pi}$ and diverges, while a smooth function has finite total and zero quadratic variation | [6](06-brownian-motion.md) | `figures/brownian-variation.svg` | `src/brownian.c#total_variation`, `src/brownian.c#quadratic_variation` | `tests/test_brownian.c#test_total_variation_diverges`, `tests/test_brownian.c#test_smooth_function_has_no_quadratic_variation` |

## Checks and tolerances

Each sample is a run of the seeded generator. For S02 and S03 the deviation of $\bar X_n$ is measured over $R = 2000$ independent replications: $D_n = \frac{1}{R}\sum_{\text{rep}} (\bar X_n - \mu)^2$ and the frequency $F_n$ of $\lvert \bar X_n - \mu \rvert \ge \varepsilon$. The confidence band for $n D_n/\sigma^2$ is $1 \pm 4\sqrt{(\kappa_n - 1)/R}$ with $\kappa_n = 3 + (\kappa - 3)/n$ the kurtosis of $\bar X_n$ (four standard deviations of the mean of $R$ copies of $n(\bar X_n - \mu)^2/\sigma^2$).

| Test | What is compared | Tolerance |
|---|---|---|
| `test_uniform_moments` | mean and variance of a million uniform numbers against $1/2$ and $1/12$; all numbers in $[0, 1)$ | $4\sigma/\sqrt{n}$ (absolute) for the mean; $4\sqrt{(\kappa - 1)/n}$ (relative) for the variance |
| `test_kolmogorov_smirnov_distance` | $\sqrt{n} D_n$ of $n = 10^5$ uniform numbers, for 3 seeds | $< 1.628$ |
| `test_deviation_shrinks_like_one_over_root_n` | $n D_n/\sigma^2$ for the three steps and $n = 10, 100, 1000, 10\,000$ | within the band $1 \pm 4\sqrt{(\kappa_n - 1)/R}$ |
| `test_deviation_slope_is_minus_one_half` | least-squares slope of $\log_{10}\sqrt{D_n}$ against $\log_{10} n$ over the four $n$, for the three steps | within 0.03 of $-1/2$ |
| `test_chebyshev_bound_and_weak_law` | sign step, $\varepsilon = 0.1$, $n = 100, 1000, 10\,000$: $F_n$ against $\sigma^2/(n\varepsilon^2)$; $F_n$ does not increase with $n$; $F_{10\,000}$ | $F_n \le$ bound; non-increasing; $\le 0.001$ |
| `test_normal_distribution_function` | $\Phi$ at 0, 1.95996 and −2.32635 against 0.5, 0.975 and 0.01 | $1 \times 10^{-15}$, $1 \times 10^{-14}$ |
| `test_sums_pass_the_normality_test_as_n_grows` | $\sqrt{R}\,D$ of $R = 2000$ standardised sums, three steps, $n = 1$ and $n = 10\,000$ | $> 1.628$; $\le 1.628$ (1 % point) |
| `test_standardised_sums_have_mean_zero_and_variance_one` | $N = 80\,000$ sums of 100 steps over 40 seeds, three steps: mean and variance | $4/\sqrt{N}$; $4\sqrt{(\kappa_n - 1)/N}$ |
| `test_sampled_distance_follows_the_exact_one` | $D$ of 2000 sums against the exact $d_n$, sign and exponential step, $n = 1, 4, 16, 64$ | $1.950/\sqrt{R}$ (0.1 % point) |
| `test_exact_distance_for_few_steps` | $d_1$, $d_2$ of the sign step and $d_1$ of the exponential step against 0.34134, 1/4 and 0.15866 | $1 \times 10^{-12}$ (relative) |
| `test_distance_falls_like_one_over_root_n` | $\sqrt{n}\,d_n$ at $n = 10\,000$ against $1/\sqrt{2\pi}$ and $1/(3\sqrt{2\pi})$ | $1 \times 10^{-4}$; $1 \times 10^{-3}$ (relative) |
| `test_berry_esseen_bound` | largest $\sqrt{n}\,d_n$ over $n \le 300$ against $0.4748\,\rho$ with $\rho = 1$ and $12/e - 2$ | $\le$ bound |
| `test_occupation_and_first_return_by_enumeration` | $u_k$ and $f_k$ for $k \le 6$ in 1, 2 and 3 dimensions against the distribution moved over the lattice | $1 \times 10^{-14}$ (absolute) |
| `test_one_dimension_returns_surely` | $n = 500$: visits against $(2n+1)u_n$; probability of no return against $u_n$; $u_n\sqrt{\pi n}$ against 1 | $1 \times 10^{-12}$; $1 \times 10^{-10}$; $1/n$ (relative) |
| `test_two_dimensions_visits_grow_like_the_logarithm` | visits between $n = 500$ and 1000 against $\ln 2/\pi$; the return probability still grows | $1/500$ (relative); strictly |
| `test_three_dimensions_visits_against_the_closed_form` | $U$ by quadrature against the product of gamma functions; $1 - 1/U$ against 0.340537 | $1 \times 10^{-9}$; $2 \times 10^{-6}$ (relative) |
| `test_three_dimensions_return_probability_from_the_series` | $1 - 1/U$ from 500 exact terms and the tail against 0.340537 | $1 \times 10^{-4}$ (relative) |
| `test_simulated_walks_return_as_often_as_predicted` | share of walks that return within 1000 steps, 1, 2 and 3 dimensions, against the exact probability | 4 standard errors |
| `test_simulated_returns_are_unbiased` | standard scores of 100 seeds (2000 walks of 100 steps in space): mean and variance against 0 and 1 | 0.4; 0.57 (4 standard errors) |
| `test_closed_forms_solve_the_one_step_equations` | $N = 50$, every $i$, $p = 0.3, 0.49, 0.5, 0.55$: ruin probability and duration against elimination | $1 \times 10^{-12}$; $1 \times 10^{-9}$ (absolute) |
| `test_limits_of_the_ruin_probability` | fair game; $p = 1/2 + 10^{-9}$; $N = 400$ with $p = 0.6$ against $(q/p)^i$; $N = 4000$ with $p = 0.4$ against 1 | $1 \times 10^{-15}$; $1 \times 10^{-6}$; $1 \times 10^{-12}$ (relative) |
| `test_simulated_ruin_within_the_confidence_interval` | share of ruined players in 40 000 games, six choices of $p$, $i$, $N$ | 4 standard errors |
| `test_simulated_duration_within_the_confidence_interval` | mean number of rounds of the same six | 4 standard errors |
| `test_simulated_ruin_is_unbiased` | standard scores of 100 seeds (2000 games): mean and variance against 0 and 1 | 0.4; 0.57 (4 standard errors) |
| `test_stationary_distribution` | $\pi$ of the three chains against the closed forms, and $\pi P$ against $\pi$ | $1 \times 10^{-14}$ (absolute, both together) |
| `test_second_eigenvalue` | $\lambda$ of the three chains against $1 - a - b$, $(1 + \cos(2\pi/7))/2$ and $1 - 1/10$ | $1 \times 10^{-10}$ (relative) |
| `test_distance_shrinks_by_the_second_eigenvalue` | $d(t)$ of two states against $0.25 \cdot 0.6^t$; $d(t+1)/d(t)$ of the ring at $t = 40$ and of the urn at $t = 100$ against $\lambda$ | $1 \times 10^{-10}$; $1 \times 10^{-8}$; $1 \times 10^{-4}$ (relative) |
| `test_empirical_distribution_converges_at_the_predicted_rate` | a million runs of two states: share in state 0 after 1 to 5 steps; the rate from step 1 to step 5 against 0.6 | 4 standard errors; 2.2 % (4 standard errors) |
| `test_variance_of_the_time_average` | 4000 stationary runs of 1000 steps: mean and $n$ times the variance of the time share; above 3 times the value of independent draws | 4 standard errors; $4\sqrt{2/4000}$ (relative) |
| `test_normal_draws` | $\sqrt{n} D_n$ of 100 000 normal draws, 3 seeds | $\le 1.628$ (1 % point) |
| `test_covariance_is_the_smaller_time` | mean of $B_sB_t$ over 50 000 paths against $\min(s, t)$, 36 pairs, forward and refined paths | 4 standard errors |
| `test_quadratic_variation_at_a_fine_mesh` | $Q_n$ of one path with $n = 2^{20}$ against $t = 1$, 2.5, 0.2 | 1 %; $4\sqrt{2/n} = 0.55$ % |
| `test_quadratic_variation_error_falls_like_one_over_root_n` | 2000 refined paths, $n = 1, 4, \dots, 1024$: mean and mean square of $Q_n - t$ against 0 and $2t^2/n$ | 4 standard errors; $4\sqrt{(\kappa_n - 1)/2000}$ (relative) |
| `test_total_variation_diverges` | $V_n$ for $n = 2^8$ to $2^{20}$ against $\sqrt{2nt/\pi}$; grows | $4\sqrt{(\pi/2 - 1)/n}$ (relative); strictly |
| `test_smooth_function_has_no_quadratic_variation` | $\sin s$ on $[0, 1]$, $n = 1000$: $nQ_n$ against $1/2 + \sin(2)/4$; $V_n$ against $\sin 1$ | $1 \times 10^{-5}$; $1 \times 10^{-12}$ (relative) |

## Public functions that state no law

These are plumbing; they appear here so that the check can tell "not a law" from "forgotten".

| Function | What it is |
|---|---|
| `src/svg.c#svg_plot` | writes the line and point charts of this handbook (`make theory-figs`) |
