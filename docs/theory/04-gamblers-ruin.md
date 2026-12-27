# 4. The gambler's ruin

A player with $i$ coins bets one coin a round against a bank until the player is ruined or owns all $N$ coins. This is a random walk with two absorbing ends, and it has closed answers to both questions one would ask: who wins, and how long it takes. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S09 — The probability of ruin

**Statement.** Each round wins one coin with probability $p$ and loses one with probability $q = 1 - p$. From $i$ coins, $0 \le i \le N$, the probability of reaching 0 before $N$ is

$$h_i = \frac{(q/p)^i - (q/p)^N}{1 - (q/p)^N} \quad (p \ne q), \qquad h_i = 1 - \frac{i}{N} \quad (p = q) .$$

For a goal that is out of reach, $N \to \infty$, this becomes $\min\big(1, (q/p)^i\big)$: against an unlimited bank the player is ruined surely unless each round favours the player.

![Probability of ruin against the stake](figures/ruin-probability.svg)

*Figure: probability of ruin for $N = 20$ against the starting stake $i$ for four values of $p$: the formula (lines) and 20 000 simulated games per point (dots). A disadvantage of 5 % per round turns the even chance at $i = 10$ into 0.74.*

**Assumptions and where they break.** Rounds are independent with the same $p$, and the stake is always one coin. Betting everything at once is a different walk, and better for the player when $p < 1/2$ (Dubins and Savage).

**Proof outline.** Conditioning on the first round gives $h_i = p\,h_{i+1} + q\,h_{i-1}$ with $h_0 = 1$, $h_N = 0$. The differences $h_{i+1} - h_i$ are multiplied by $q/p$ at every step, so $h$ is a constant plus a multiple of $(q/p)^i$, and the ends fix both. See Feller, *An Introduction to Probability Theory and Its Applications*, vol. I, 3rd ed., chapter XIV.

**Code.** `ruin_probability` in `src/ruin.c` evaluates the formula through $e^x - 1$, which keeps its digits near $p = 1/2$ and for large $N$; `ruin_simulate` plays the games.

**Numerical check.** `test_closed_forms_solve_the_one_step_equations`: for $N = 50$, every $i$ and $p = 0.3, 0.49, 0.5, 0.55$ the formula equals the solution of the one-step equations by elimination within $1 \times 10^{-12}$. `test_limits_of_the_ruin_probability`: $p = 1/2 + 10^{-9}$ against the fair game, and $N = 400$ and 4000 against the unlimited bank. `test_simulated_ruin_within_the_confidence_interval`: for six pairs of players (40 000 games each) the share of ruined players is within 4 standard errors $\sqrt{h(1 - h)/40\,000}$ of the formula; a correct program fails one of the six in 0.04 % of the runs. `test_simulated_ruin_is_unbiased`: over 100 other seeds the standard scores have mean 0 within $4/\sqrt{100}$ and variance 1 within $4\sqrt{2/100}$.

## S10 — The length of the game

**Statement.** The expected number of rounds is

$$D_i = \frac{i}{q - p} - \frac{N}{q - p}\cdot\frac{1 - (q/p)^i}{1 - (q/p)^N} \quad (p \ne q), \qquad D_i = i\,(N - i) \quad (p = q) .$$

![Expected length of the game](figures/ruin-duration.svg)

*Figure: expected number of rounds for $N = 20$ against the stake $i$, formula (lines) and simulated games (dots). From half of the coins the fair game lasts longest; from a high stake a losing game can last longer than a fair one, because it takes back the lead first.*

**Assumptions and where they break.** As in S09. The mean hides a long tail: with one coin against 999 the fair game lasts 999 rounds on average, although half of all games end in the first round.

**Proof outline.** Conditioning on the first round gives $D_i = 1 + p\,D_{i+1} + q\,D_{i-1}$ with $D_0 = D_N = 0$. A particular solution is $i/(q - p)$, or $-i^2$ in the fair game; adding the solutions of the equation in S09 satisfies the ends (Feller, vol. I, chapter XIV, section 3).

**Code.** `ruin_duration` in `src/ruin.c`; `ruin_simulate` returns the mean and the variance of the number of rounds.

**Numerical check.** `test_closed_forms_solve_the_one_step_equations`: as in S09, within $1 \times 10^{-9}$ rounds. `test_simulated_duration_within_the_confidence_interval`: for the same six pairs the mean length is within 4 standard errors of the formula, with the variance taken from the games themselves.

## References

- W. Feller, *An Introduction to Probability Theory and Its Applications*, vol. I, 3rd ed., Wiley 1968, chapter XIV.
- L. E. Dubins and L. J. Savage, *How to Gamble If You Must*, McGraw-Hill 1965.
