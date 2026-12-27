# 5. The stationary distribution of a Markov chain

A Markov chain forgets where it started. This page says what is left when it has forgotten (the stationary distribution), how fast that happens (the second eigenvalue), and what the memory costs when averages are taken along a single run. Three chains with known answers are used:

- the two-state chain that goes $0 \to 1$ with probability $a = 0.1$ and $1 \to 0$ with $b = 0.3$;
- the lazy walk on a ring of $m = 7$ places, which stays with probability $1/2$ and steps to each neighbour with $1/4$;
- the urn of Ehrenfest with $N = 10$ balls: with probability $1/2$ nothing happens, otherwise a ball chosen at random changes sides. The state is the number of balls on the left.

Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S11 — There is one stationary distribution

**Statement.** Let $P$ be the matrix of an irreducible chain on finitely many states. There is exactly one distribution $\pi$ with $\pi P = \pi$, and all its entries are positive. For the three chains it is

$$\pi = \Big(\frac{b}{a+b}, \frac{a}{a+b}\Big), \qquad \pi_i = \frac1m, \qquad \pi_i = \binom{N}{i}2^{-N} .$$

![Stationary distribution of the urn](figures/markov-stationary.svg)

*Figure: stationary distribution of the urn, by elimination (line) and as the share of time a single run of 100 000 steps, started with the left side empty, spent in each state (dots).*

**Assumptions and where they break.** Irreducible: every state can be reached from every other one. A chain with two closed parts has a stationary distribution on each, and any mixture of them.

**Proof outline.** The expected number of visits to $j$ between two visits to a fixed state is an invariant measure; it is finite because the chain is finite, and unique up to a factor because of irreducibility. For the three chains check $\pi_i P_{ij} = \pi_j P_{ji}$ and add up over $i$. See Levin, Peres and Wilmer, *Markov Chains and Mixing Times*, 2nd ed., section 1.5.

**Code.** `markov_stationary` in `src/markov.c` removes one state after the other and spreads its probabilities over the rest (Grassmann, Taksar and Heyman 1985); there is no subtraction in it, so no digits are lost. `markov_step` multiplies a distribution by $P$; `markov_run` lets a chain run.

**Numerical check.** `test_stationary_distribution`: for the three chains the entries equal the closed forms and are reproduced by one more step, both errors together within $1 \times 10^{-14}$.

## S12 — The second eigenvalue sets the rate

**Statement.** If the chain is also aperiodic, then from every start the distribution $\mu_t = \mu_0P^t$ tends to $\pi$. For a reversible chain the distance

$$d(t) = \tfrac12\sum_i \lvert \mu_t(i) - \pi(i) \rvert \le C\,\lambda^t, \qquad \lambda = \max\{\lvert\lambda_k\rvert : \lambda_k \ne 1\} \text{ over the eigenvalues of } P,$$

and $d(t+1)/d(t) \to \lambda$ unless $\mu_0$ happens to have no part along that eigenvector. For the three chains

$$\lambda = 1 - a - b = 0.6, \qquad \lambda = \tfrac12\big(1 + \cos\tfrac{2\pi}{m}\big) = 0.8117, \qquad \lambda = 1 - \frac1N = 0.9 ,$$

and for the two-state chain $\mu_t(0) - \pi_0 = (\mu_0(0) - \pi_0)\,\lambda^t$ holds exactly for every $t$.

![Distance from the stationary distribution](figures/markov-rate.svg)

*Figure: $\log_{10} d(t)$ from state 0 for the three chains (lines), and for the two-state chain as measured on a million simulated runs (dots). The lines become straight with slope $\log_{10}\lambda$.*

**Assumptions and where they break.** Without the lazy step the urn and a ring of even length alternate between even and odd states, $-1$ is an eigenvalue and $d(t)$ does not fall. A simulated distribution cannot follow the line for ever: with $R$ runs its own error is about $1/\sqrt{R}$, here $4 \times 10^{-4}$. The dot at $t = 9$ is 3.4 of these errors low; 300 other seeds give a mean score of 0.01 there, so it is chance and was left as it came out.

**Proof outline.** Reversibility makes $P$ symmetric after scaling with $\sqrt{\pi}$, so it has real eigenvalues $1 = \lambda_1 > \lambda_2 \ge \dots > -1$ and a full set of eigenvectors; expand $\mu_0 - \pi$ in them. The eigenvectors of the ring are cosines and sines; those of the urn come from its product structure, $N$ balls that forget independently. See Levin, Peres and Wilmer, sections 12.1 to 12.3.

**Code.** `markov_second_eigenvalue` multiplies $\mu_0 - \pi$ by $P$ over and over and returns the factor by which it shrinks; `markov_distance` is $d$.

**Numerical check.** `test_second_eigenvalue`: the three values within a relative $1 \times 10^{-10}$. `test_distance_shrinks_by_the_second_eigenvalue`: $d(t)$ of the two-state chain equals $0.25 \cdot 0.6^t$ within $1 \times 10^{-10}$; $d(41)/d(40)$ of the ring equals $\lambda$ within $1 \times 10^{-8}$ and $d(101)/d(100)$ of the urn within $1 \times 10^{-4}$, where the next eigenvalue still contributes $(0.8/0.9)^{100} = 8 \times 10^{-6}$. `test_empirical_distribution_converges_at_the_predicted_rate`: the share of a million runs in state 0 after 1 to 5 steps is within 4 standard errors of $0.75 + 0.25 \cdot 0.6^t$, and the rate from step 1 to step 5 equals 0.6 within 4 standard errors, 2.2 %.

## S13 — Averages along one run

**Statement.** The share of time that one run spends in a state tends to its stationary probability. For the two-state chain started from $\pi$, the share $\bar T_n$ of $n$ steps in state 0 has mean $\pi_0$ and

$$n\,\mathrm{Var}\,\bar T_n = \pi_0\pi_1\left[\frac{1+\lambda}{1-\lambda} - \frac{2\lambda(1 - \lambda^n)}{n(1-\lambda)^2}\right] \longrightarrow \pi_0\pi_1\,\frac{1+\lambda}{1-\lambda} .$$

With $\lambda = 0.6$ the variance is four times that of independent draws: 1000 correlated steps are worth 250 independent ones.

![Variance of the time share](figures/markov-variance.svg)

*Figure: $\log_{10}$ of the variance of the time share of state 0 over 2000 runs against $\log_{10} n$ (dots), the formula (line) and what independent draws would give (grey).*

**Assumptions and where they break.** The start is drawn from $\pi$; from a fixed start there is an additional bias of order $1/n$. For negative $\lambda$ the factor is below 1 and correlated steps are better than independent ones.

**Proof outline.** The covariance of the indicator of state 0 at two times $k$ steps apart is $\pi_0\pi_1\lambda^k$ by S12. Add it up over all pairs. See Levin, Peres and Wilmer, section 12.6.

**Code.** `markov_run` returns the shares of time.

**Numerical check.** `test_variance_of_the_time_average`: over 4000 runs of 1000 steps the mean share is within 4 standard errors of 0.75, and $n$ times the mean square deviation is within a relative $4\sqrt{2/4000} = 0.09$ of the formula, 0.7486.

## References

- D. A. Levin, Y. Peres and E. L. Wilmer, *Markov Chains and Mixing Times*, 2nd ed., American Mathematical Society 2017, chapters 1 and 12.
- W. K. Grassmann, M. I. Taksar and D. P. Heyman, "Regenerative analysis and steady state distributions for Markov chains", *Operations Research* 33 (1985) 1107–1116.
