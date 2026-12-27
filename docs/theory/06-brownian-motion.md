# 6. Brownian motion and quadratic variation

Brownian motion is what a random walk looks like from far away: continuous, but so rough that its length is infinite and the sum of its *squared* steps does not vanish. That sum equals the elapsed time, on every single path. It is the reason why stochastic calculus has an extra term. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S14 — Brownian motion on a mesh

**Statement.** Standard Brownian motion is the Gaussian process with $B_0 = 0$, continuous paths, mean 0 and

$$\mathrm{E}\,B_sB_t = \min(s, t) ,$$

or, equivalently, with independent increments $B_t - B_s \sim N(0, t - s)$. Its values on a mesh can be drawn in two ways with the same law: forwards, by adding increments, or by halving the mesh, where the value in the middle of an interval of length $h$, given the two ends, is normal with the mean of the ends and variance $h/4$.

![One path at three meshes](figures/brownian-refine.svg)

*Figure: one path on $[0, 1]$ at meshes of 16, 128 and 1024 steps. Halving the mesh keeps the old points and adds detail between them.*

**Assumptions and where they break.** A computer knows the path only at the mesh points; there the law is exact, not an approximation. Statements about all times at once, such as the maximum, are not exact on a mesh.

**Proof outline.** For $s \le t$, $\mathrm{E}\,B_sB_t = \mathrm{E}\,B_s^2 + \mathrm{E}\,B_s(B_t - B_s) = s$. A Gaussian process is determined by its means and covariances, and the midpoint rule reproduces them. Lévy's construction repeats the halving for ever and gets a continuous limit. See Mörters and Peres, *Brownian Motion*, section 1.1.

**Code.** `normal_draw` in `src/brownian.c` is the method of Box and Muller; `brownian_path` adds increments; `brownian_refine` halves the mesh.

**Numerical check.** `test_normal_draws`: 100 000 draws from each of 3 seeds pass the Kolmogorov–Smirnov test of [page 2](02-central-limit-theorem.md) at the 1 % point. `test_covariance_is_the_smaller_time`: over 50 000 paths the mean of $B_sB_t$ is within 4 standard errors, $\sqrt{(st + s^2)/50\,000}$ for $s \le t$, of $s$ for all 36 pairs of 8 mesh points, for paths built forwards and for paths grown from a single step.

## S15 — The quadratic variation is the elapsed time

**Statement.** For the mesh $t_k = kt/n$ let $Q_n = \sum_{k=1}^{n}(B_{t_k} - B_{t_{k-1}})^2$. Then

$$\mathrm{E}\,Q_n = t, \qquad \mathrm{E}\,(Q_n - t)^2 = \frac{2t^2}{n} ,$$

so $Q_n \to t$ in mean square, and along the meshes $n = 2^l$ of repeated halving also with probability 1.

![Quadratic variation of paths under refinement](figures/brownian-quadratic.svg)

*Figure: $Q_n$ of five paths on $[0, 1]$ against $\log_2 n$ while the mesh is halved, with the band $1 \pm 2\sqrt{2/n}$ (grey). The limit is not a mean over paths: every path has it.*

**Assumptions and where they break.** The mesh must not depend on the path. If the points may be chosen after seeing the path, the sum of squares can be made as large as one likes. Real records of Brownian particles are smooth below the time in which the velocity is forgotten, and there $Q_n$ falls to 0.

**Proof outline.** The $n$ terms are independent, each $(t/n)Z^2$ with $Z$ standard normal; $\mathrm{E}\,Z^2 = 1$ and $\mathrm{Var}\,Z^2 = 2$. Along $n = 2^l$ the errors $2t^2/n$ can be summed, and the Borel–Cantelli lemma gives convergence with probability 1. See Mörters and Peres, theorem 1.35.

**Code.** `quadratic_variation` in `src/brownian.c`.

**Numerical check.** `test_quadratic_variation_at_a_fine_mesh`: for $t = 1$, 2.5 and 0.2 a single path with $n = 2^{20}$ steps has $Q_n$ within 1 % of $t$, and within the sharper $4\sqrt{2/n} = 0.55$ %. `test_quadratic_variation_error_falls_like_one_over_root_n`: over 2000 paths refined from $n = 1$ to 1024, the mean of $Q_n - t$ is within 4 standard errors of 0 and its mean square within a relative $4\sqrt{(\kappa_n - 1)/2000}$ of $2t^2/n$, $\kappa_n = 3 + 12/n$ the kurtosis of $Q_n$.

## S16 — The total variation is infinite

**Statement.** With $V_n = \sum_k \lvert B_{t_k} - B_{t_{k-1}} \rvert$,

$$\mathrm{E}\,V_n = \sqrt{\frac{2nt}{\pi}} \longrightarrow \infty ,$$

while a function $f$ with a continuous derivative has $V_n \to \int_0^t \lvert f'(s) \rvert\,\mathrm{d}s$ and $n\,Q_n \to t\int_0^t f'(s)^2\,\mathrm{d}s$, so $Q_n \to 0$.

![Total and quadratic variation against the mesh](figures/brownian-variation.svg)

*Figure: $\log_{10}$ of $V_n$ and $Q_n$ against $\log_{10} n$ for one Brownian path on $[0, 1]$ and for $\sin s$. The path has a finite $Q$ and an infinite $V$, the smooth function a finite $V$ and a vanishing $Q$.*

**Assumptions and where they break.** As in S15.

**Proof outline.** $\mathrm{E}\lvert Z \rvert = \sqrt{2/\pi}$ and the scale of a step is $\sqrt{t/n}$. If $V_n$ stayed bounded, $Q_n \le V_n \max_k\lvert B_{t_k} - B_{t_{k-1}}\rvert$ would tend to 0, because continuous paths have small steps on a fine mesh; that contradicts S15. For smooth $f$ use the mean value theorem.

**Code.** `total_variation` and `quadratic_variation` in `src/brownian.c`.

**Numerical check.** `test_total_variation_diverges`: for $t = 1.5$ and $n = 2^8, 2^{12}, 2^{16}, 2^{20}$, $V_n$ grows and is within a relative $4\sqrt{(\pi/2 - 1)/n}$ of the formula (4 standard errors). `test_smooth_function_has_no_quadratic_variation`: for $\sin s$ on $[0, 1]$ with $n = 1000$, $nQ_n = \frac12 + \frac14\sin 2$ within $1 \times 10^{-5}$ (the midpoint rule leaves a relative error of order $1/n^2$) and $V_n = \sin 1$ within $1 \times 10^{-12}$.

## References

- P. Mörters and Y. Peres, *Brownian Motion*, Cambridge University Press 2010, chapter 1.
- R. Durrett, *Probability: Theory and Examples*, 5th ed., Cambridge University Press 2019, chapter 7.
