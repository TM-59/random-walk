# Measured values

Written by `make theory-figs` (tests/theory_figs.c); do not edit by hand.

R = 2000 replications per point; every seed is fixed.

| Figure | Point | Value |
|---|---|---|
| uniform | 100 000 numbers, seed 7 | 1 of 20 bins outside the 2-sigma band; sqrt(n) D_n = 1.0038 |
| deviation | sign, n = 3 | n D_n / sigma^2 = 1.0267 |
| deviation | sign, n = 10 | n D_n / sigma^2 = 1.0260 |
| deviation | sign, n = 30 | n D_n / sigma^2 = 0.9722 |
| deviation | sign, n = 100 | n D_n / sigma^2 = 0.9853 |
| deviation | sign, n = 300 | n D_n / sigma^2 = 0.9729 |
| deviation | sign, n = 1000 | n D_n / sigma^2 = 0.9994 |
| deviation | sign, n = 3000 | n D_n / sigma^2 = 0.9974 |
| deviation | uniform, n = 3 | n D_n / sigma^2 = 0.9881 |
| deviation | uniform, n = 10 | n D_n / sigma^2 = 1.0197 |
| deviation | uniform, n = 30 | n D_n / sigma^2 = 1.0015 |
| deviation | uniform, n = 100 | n D_n / sigma^2 = 0.9854 |
| deviation | uniform, n = 300 | n D_n / sigma^2 = 1.0257 |
| deviation | uniform, n = 1000 | n D_n / sigma^2 = 1.0585 |
| deviation | uniform, n = 3000 | n D_n / sigma^2 = 1.0227 |
| deviation | exponential, n = 3 | n D_n / sigma^2 = 1.0078 |
| deviation | exponential, n = 10 | n D_n / sigma^2 = 0.9617 |
| deviation | exponential, n = 30 | n D_n / sigma^2 = 0.9741 |
| deviation | exponential, n = 100 | n D_n / sigma^2 = 0.9682 |
| deviation | exponential, n = 300 | n D_n / sigma^2 = 0.9741 |
| deviation | exponential, n = 1000 | n D_n / sigma^2 = 1.0186 |
| deviation | exponential, n = 3000 | n D_n / sigma^2 = 0.9635 |
| paths | walk 1, seed 2000 | S_n / n at n = 100 000: -0.00012 (3 / sqrt(n) = 0.00949) |
| paths | walk 2, seed 2001 | S_n / n at n = 100 000: 0.00486 (3 / sqrt(n) = 0.00949) |
| paths | walk 3, seed 2002 | S_n / n at n = 100 000: -0.00032 (3 / sqrt(n) = 0.00949) |
| paths | walk 4, seed 2003 | S_n / n at n = 100 000: 0.00274 (3 / sqrt(n) = 0.00949) |
| paths | walk 5, seed 2004 | S_n / n at n = 100 000: -0.00246 (3 / sqrt(n) = 0.00949) |
| chebyshev | n = 10 | frequency 0.7645, bound 1.0000, normal 0.7518 |
| chebyshev | n = 30 | frequency 0.5755, bound 1.0000, normal 0.5839 |
| chebyshev | n = 100 | frequency 0.3765, bound 1.0000, normal 0.3173 |
| chebyshev | n = 200 | frequency 0.1675, bound 0.5000, normal 0.1573 |
| chebyshev | n = 300 | frequency 0.0890, bound 0.3333, normal 0.0833 |
| chebyshev | n = 500 | frequency 0.0290, bound 0.2000, normal 0.0253 |
| chebyshev | n = 1000 | frequency 0.0025, bound 0.1000, normal 0.0016 |
| chebyshev | n = 2000 | frequency 0.0000, bound 0.0500, normal 0.0000 |
| chebyshev | n = 3000 | frequency 0.0000, bound 0.0333, normal 0.0000 |
