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

Probability and stochastic processes: Central limit theorem, Recurrence of random walks (Pólya), Gambler's ruin, Markov chain stationary distribution, Brownian motion and quadratic variation, Itô's formula, Poisson process, Monte Carlo error and variance reduction.

## License

MIT, see [LICENSE](LICENSE).
