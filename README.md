# random-walk

Probability and stochastic processes in C11: limit theorems, random walks, Markov chains and Brownian motion, each theorem checked numerically.

Plain C11 with only `libm`. Every theorem the code relies on is stated in the theory handbook ([docs/theory](docs/theory/README.md)) with its assumptions, a proof outline or a reference, a figure, the function that implements it and the test that checks it numerically. Every random number comes from a seeded generator, so every run is reproducible.

## Models

### The law of large numbers

The mean $\bar X_n$ of $n$ independent steps settles at the expectation $\mu$, and its root-mean-square deviation is exactly $\sigma/\sqrt{n}$; Chebyshev's inequality turns this into the weak law. For the simple random walk $S_n$ with steps $\pm 1$ it says $S_n/n \to 0$. The steps are the sign step, the uniform step and the exponential step, drawn from xoshiro256\*\* whose uniformity is checked first ([src/walk.c](src/walk.c), theory in [docs/theory/01-law-of-large-numbers.md](docs/theory/01-law-of-large-numbers.md)).

![Root-mean-square deviation against n](docs/theory/figures/deviation.svg)

![Running means of random walks](docs/theory/figures/paths.svg)

What `make test` compares with theory (measured on the current code; $R = 2000$ replications per point, fixed seeds; the band for $n D_n/\sigma^2$ is $1 \pm 4\sqrt{(\kappa_n - 1)/R}$, four standard deviations):

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| $n D_n/\sigma^2$, three steps, $n = 10, 100, 1000, 10\,000$ (12 points) | between 0.964 and 1.047 | 1 | band $\pm 0.12$ to $\pm 0.14$ |
| Slope of $\log_{10}\sqrt{D_n}$ against $\log_{10} n$ (sign, uniform, exponential) | $-0.5023$, $-0.4990$, $-0.5034$ | $-1/2$ | 0.03 |
| Frequency of $\lvert S_n/n \rvert \ge 0.1$, $n = 100, 1000, 10\,000$ | 0.3595, 0.0015, 0 | Chebyshev bound 1, 0.1, 0.01 | below the bound, falling to 0 |
| Mean and variance of a million uniform numbers | 0.5001921, 0.0833883 | 1/2, 1/12 | 0.0012; 0.36 % |
| $\sqrt{n} D_n$ of 100 000 uniform numbers, three seeds | 0.805, 0.598, 0.904 | Kolmogorov 1 % point 1.628 | below 1.628 |

Chebyshev's bound holds but is crude: the frequency falls like $e^{-n\varepsilon^2/2}$ (the normal approximation), far faster than the bound's $1/n$.

### The central limit theorem

The sum of $n$ independent steps, measured in units of its own standard deviation, follows the normal curve once $n$ is large, whatever the step looks like ([src/clt.c](src/clt.c), theory in [docs/theory/02-central-limit-theorem.md](docs/theory/02-central-limit-theorem.md)). Samples of 2000 sums are put to a Kolmogorov–Smirnov test, and the distance that is left at finite $n$ is computed from the exact binomial and gamma distributions.

![Distribution of standardised sums of the exponential step](docs/theory/figures/clt-cdf.svg)

![Exact distance from the normal law against n](docs/theory/figures/clt-distance.svg)

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| $\sqrt{R}\,D$ of 2000 sums at $n = 1$ (sign, uniform, exponential) | 15.310, 3.181, 7.097 | not normal | above 1.628 |
| The same at $n = 10\,000$ | 1.247, 0.728, 0.874 | normal | below 1.628 (1 % point) |
| $\sqrt{n}\,d_n$ of the sign step at $n = 10\,000$, exact distribution | 0.398932 | $1/\sqrt{2\pi} = 0.398942$ | $1 \times 10^{-4}$ |
| $\sqrt{n}\,d_n$ of the exponential step at $n = 10\,000$ | 0.132981 | $1/(3\sqrt{2\pi}) = 0.132981$ | $1 \times 10^{-3}$ |
| Largest $\sqrt{n}\,d_n$ for $n \le 300$ (sign, exponential) | 0.3987, 0.1587 | Berry–Esseen bound 0.4748, 1.146 | below the bound |

Over 100 other seeds per step the test at $n = 10\,000$ rejected 2, 1 and 0 times, as a 1 % test should.

### Recurrence of random walks (Pólya)

A walk to random neighbours of the integer lattice returns to its start surely in one and two dimensions, but only with probability 0.3405 in three ([src/polya.c](src/polya.c), theory in [docs/theory/03-recurrence.md](docs/theory/03-recurrence.md)). The probability comes from the exact step-by-step series, from Watson's integral and from simulated walks.

![Probability that the walk has returned](docs/theory/figures/polya-returned.svg)

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| Return probability in 3D, integral | 0.340537330 | 0.340537 | $2 \times 10^{-6}$ |
| The same from 500 terms of the series and its tail | 0.340539595 | 0.340537 | $1 \times 10^{-4}$ |
| Share of 200 000 simulated walks back within 1000 steps, 3D | 0.32990 | 0.33147 (exact for 1000 steps) | 4 standard errors (1.5 seen) |
| The same with 20 000 walks, 1D and 2D | 0.97525, 0.67610 | 0.97477, 0.67822 | 4 standard errors (0.4 and 0.6 seen) |
| Visits gained in 2D from 1000 to 2000 steps | 0.220397 | $\ln 2/\pi = 0.220636$ | 0.2 % |

### The gambler's ruin

A player with $i$ of $N$ coins bets one coin a round until all or nothing is left. The probability of ruin and the length of the game have closed forms ([src/ruin.c](src/ruin.c), theory in [docs/theory/04-gamblers-ruin.md](docs/theory/04-gamblers-ruin.md)). A bet on a colour in roulette with two zeros, $p = 9/19$, looks almost fair, but it turns an even chance at 10 of 20 coins into a ruin probability of 0.74.

![Probability of ruin against the stake](docs/theory/figures/ruin-probability.svg)

| Check (40 000 games) | Ruined | Formula | Rounds | Formula |
|---|---|---|---|---|
| $p = 1/2$, 10 of 20 coins | 0.50025 | 0.50000 | 100.12 | 100.00 |
| $p = 9/19$, 10 of 20 coins | 0.74030 | 0.74147 | 92.31 | 91.76 |
| $p = 0.49$, 50 of 100 coins | 0.88287 | 0.88083 | 1893.1 | 1904.1 |
| $p = 0.6$, 3 of 20 coins | 0.29500 | 0.29608 | 55.46 | 55.39 |

Every number is within 4 standard errors (the tolerance; the largest deviation seen is 1.7), and both formulas agree with a direct solution of the one-step equations to $1 \times 10^{-11}$.

### The stationary distribution of a Markov chain

A chain forgets its start: its distribution tends to the one $\pi$ with $\pi P = \pi$, and the distance shrinks per step by the second eigenvalue $\lambda$ ([src/markov.c](src/markov.c), theory in [docs/theory/05-markov-chain.md](docs/theory/05-markov-chain.md)). The same number says what averages along a single run are worth: with $\lambda = 0.6$, 1000 steps count as much as 250 independent draws.

![Distance from the stationary distribution](docs/theory/figures/markov-rate.svg)

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| $\lambda$ of two states, a ring of 7 and an urn of 10 balls | 0.6, 0.811744901, 0.9 | $1 - a - b$, $(1 + \cos(2\pi/7))/2$, $1 - 1/10$ | $1 \times 10^{-10}$ |
| Share of a million runs in state 0 after 1, 3 and 5 steps | 0.899882, 0.803983, 0.769426 | 0.900000, 0.804000, 0.769440 | 4 standard errors |
| Rate from these shares, step 1 to step 5 | 0.60001 | 0.6 | 2.2 % |
| $n\,\mathrm{Var}$ of the time share, 4000 runs of 1000 steps | 0.7336 | 0.7486 (0.1875 for independent draws) | 8.9 % |

Over 200 other seeds the standard scores of the share after 5 steps have mean 0.03 and variance 1.06, those of the variance 0.05 and 0.91: no bias is visible.

### Brownian motion and quadratic variation

On a mesh of $n$ steps the squared increments of a Brownian path add up to the elapsed time $t$, on every single path, while the absolute increments add up to infinity ([src/brownian.c](src/brownian.c), theory in [docs/theory/06-brownian-motion.md](docs/theory/06-brownian-motion.md)). Paths are drawn forwards or by halving the mesh, which refines one and the same path.

![Quadratic variation while the mesh is halved](docs/theory/figures/brownian-quadratic.svg)

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| $\sum(\Delta B)^2$ of one path, $n = 2^{20}$, $t = 1$, 2.5, 0.2 | 0.99835, 2.49819, 0.19969 | $t$ | 1 % (0.17 %, 0.07 % and 0.15 % seen) |
| Mean of $(Q_n - t)^2$ over 2000 paths, $t = 3$, $n = 1024$ | 0.01695 | $2t^2/n = 0.01758$ | 13 % (4 standard errors) |
| $\sum\lvert\Delta B\rvert$, $n = 2^{20}$, $t = 1.5$ | 1000.18 | $\sqrt{2nt/\pi} = 1000.66$ | 0.3 % |
| Mean of $B_sB_t$, 36 pairs, 50 000 paths, forward and refined | largest deviation 1.5 and 1.6 standard errors | $\min(s, t)$ | 4 standard errors |

## Running

```sh
make               # build the tests and the figure generator
make test          # the models against theory (a few seconds)
make check         # build, tests and the theory handbook check
make theory-figs   # regenerate docs/theory/figures and values.md
make theory-check  # docs/theory against the code
```

Needs a C11 compiler and `make`; the handbook check needs Python 3 (standard library only).

## Planned models

Probability and stochastic processes: Itô's formula, Poisson process, Monte Carlo error and variance reduction.

## License

MIT, see [LICENSE](LICENSE).
