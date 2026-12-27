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

## Running

```sh
make               # build the tests and the figure generator
make test          # the models against theory (about a second)
make check         # build, tests and the theory handbook check
make theory-figs   # regenerate docs/theory/figures and values.md
make theory-check  # docs/theory against the code
```

Needs a C11 compiler and `make`; the handbook check needs Python 3 (standard library only).

## Planned models

Probability and stochastic processes: Recurrence of random walks (Pólya), Gambler's ruin, Markov chain stationary distribution, Brownian motion and quadratic variation, Itô's formula, Poisson process, Monte Carlo error and variance reduction.

## License

MIT, see [LICENSE](LICENSE).
