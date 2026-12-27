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
| clt cdf | exponential, n = 1 | D = 0.1587, sqrt(R) D = 7.096 |
| clt cdf | exponential, n = 4 | D = 0.0842, sqrt(R) D = 3.766 |
| clt cdf | exponential, n = 1000 | D = 0.0248, sqrt(R) D = 1.110 |
| clt ks | sign, n = 1 | sqrt(R) D = 15.578 |
| clt ks | sign, n = 2 | sqrt(R) D = 11.784 |
| clt ks | sign, n = 5 | sqrt(R) D = 7.788 |
| clt ks | sign, n = 10 | sqrt(R) D = 7.267 |
| clt ks | sign, n = 22 | sqrt(R) D = 4.204 |
| clt ks | sign, n = 46 | sqrt(R) D = 2.950 |
| clt ks | sign, n = 100 | sqrt(R) D = 2.348 |
| clt ks | sign, n = 215 | sqrt(R) D = 1.608 |
| clt ks | sign, n = 464 | sqrt(R) D = 2.249 |
| clt ks | sign, n = 1000 | sqrt(R) D = 1.148 |
| clt ks | sign, n = 2154 | sqrt(R) D = 1.410 |
| clt ks | sign, n = 4642 | sqrt(R) D = 0.879 |
| clt ks | sign, n = 10000 | sqrt(R) D = 1.509 |
| clt ks | uniform, n = 1 | sqrt(R) D = 3.496 |
| clt ks | uniform, n = 2 | sqrt(R) D = 1.500 |
| clt ks | uniform, n = 5 | sqrt(R) D = 0.825 |
| clt ks | uniform, n = 10 | sqrt(R) D = 0.670 |
| clt ks | uniform, n = 22 | sqrt(R) D = 0.928 |
| clt ks | uniform, n = 46 | sqrt(R) D = 0.618 |
| clt ks | uniform, n = 100 | sqrt(R) D = 0.843 |
| clt ks | uniform, n = 215 | sqrt(R) D = 0.675 |
| clt ks | uniform, n = 464 | sqrt(R) D = 0.948 |
| clt ks | uniform, n = 1000 | sqrt(R) D = 0.799 |
| clt ks | uniform, n = 2154 | sqrt(R) D = 0.927 |
| clt ks | uniform, n = 4642 | sqrt(R) D = 0.748 |
| clt ks | uniform, n = 10000 | sqrt(R) D = 0.823 |
| clt ks | exponential, n = 1 | sqrt(R) D = 7.095 |
| clt ks | exponential, n = 2 | sqrt(R) D = 4.496 |
| clt ks | exponential, n = 5 | sqrt(R) D = 3.021 |
| clt ks | exponential, n = 10 | sqrt(R) D = 2.056 |
| clt ks | exponential, n = 22 | sqrt(R) D = 1.420 |
| clt ks | exponential, n = 46 | sqrt(R) D = 1.737 |
| clt ks | exponential, n = 100 | sqrt(R) D = 1.078 |
| clt ks | exponential, n = 215 | sqrt(R) D = 0.856 |
| clt ks | exponential, n = 464 | sqrt(R) D = 0.803 |
| clt ks | exponential, n = 1000 | sqrt(R) D = 0.831 |
| clt ks | exponential, n = 2154 | sqrt(R) D = 1.114 |
| clt ks | exponential, n = 4642 | sqrt(R) D = 0.766 |
| clt ks | exponential, n = 10000 | sqrt(R) D = 0.477 |
| clt distance | sign, n = 1 | d_n = 0.341345, sqrt(n) d_n = 0.341345 (limit 0.398942) |
| clt distance | sign, n = 2 | d_n = 0.250000, sqrt(n) d_n = 0.353553 (limit 0.398942) |
| clt distance | sign, n = 4 | d_n = 0.187500, sqrt(n) d_n = 0.375000 (limit 0.398942) |
| clt distance | sign, n = 8 | d_n = 0.136719, sqrt(n) d_n = 0.386699 (limit 0.398942) |
| clt distance | sign, n = 16 | d_n = 0.098190, sqrt(n) d_n = 0.392761 (limit 0.398942) |
| clt distance | sign, n = 32 | d_n = 0.069975, sqrt(n) d_n = 0.395838 (limit 0.398942) |
| clt distance | sign, n = 64 | d_n = 0.049673, sqrt(n) d_n = 0.397387 (limit 0.398942) |
| clt distance | sign, n = 128 | d_n = 0.035193, sqrt(n) d_n = 0.398164 (limit 0.398942) |
| clt distance | sign, n = 256 | d_n = 0.024910, sqrt(n) d_n = 0.398553 (limit 0.398942) |
| clt distance | sign, n = 512 | d_n = 0.017622, sqrt(n) d_n = 0.398748 (limit 0.398942) |
| clt distance | sign, n = 1024 | d_n = 0.012464, sqrt(n) d_n = 0.398845 (limit 0.398942) |
| clt distance | sign, n = 2048 | d_n = 0.008814, sqrt(n) d_n = 0.398894 (limit 0.398942) |
| clt distance | sign, n = 4096 | d_n = 0.006233, sqrt(n) d_n = 0.398918 (limit 0.398942) |
| clt distance | sign, n = 8192 | d_n = 0.004408, sqrt(n) d_n = 0.398930 (limit 0.398942) |
| clt distance | exponential, n = 1 | d_n = 0.158655, sqrt(n) d_n = 0.158655 (limit 0.132981) |
| clt distance | exponential, n = 2 | d_n = 0.094462, sqrt(n) d_n = 0.133590 (limit 0.132981) |
| clt distance | exponential, n = 4 | d_n = 0.066700, sqrt(n) d_n = 0.133400 (limit 0.132981) |
| clt distance | exponential, n = 8 | d_n = 0.047100, sqrt(n) d_n = 0.133219 (limit 0.132981) |
| clt distance | exponential, n = 16 | d_n = 0.033277, sqrt(n) d_n = 0.133107 (limit 0.132981) |
| clt distance | exponential, n = 32 | d_n = 0.023519, sqrt(n) d_n = 0.133041 (limit 0.132981) |
| clt distance | exponential, n = 64 | d_n = 0.016627, sqrt(n) d_n = 0.133013 (limit 0.132981) |
| clt distance | exponential, n = 128 | d_n = 0.011755, sqrt(n) d_n = 0.132996 (limit 0.132981) |
| clt distance | exponential, n = 256 | d_n = 0.008312, sqrt(n) d_n = 0.132984 (limit 0.132981) |
| clt distance | exponential, n = 512 | d_n = 0.005877, sqrt(n) d_n = 0.132982 (limit 0.132981) |
| clt distance | exponential, n = 1024 | d_n = 0.004156, sqrt(n) d_n = 0.132981 (limit 0.132981) |
| clt distance | exponential, n = 2048 | d_n = 0.002938, sqrt(n) d_n = 0.132981 (limit 0.132981) |
| clt distance | exponential, n = 4096 | d_n = 0.002078, sqrt(n) d_n = 0.132981 (limit 0.132981) |
| clt distance | exponential, n = 8192 | d_n = 0.001469, sqrt(n) d_n = 0.132981 (limit 0.132981) |
| polya returned | 1 D, 2 steps | simulated 0.50835, exact 0.50000, standard error 0.00354 |
| polya returned | 1 D, 6 steps | simulated 0.68785, exact 0.68750, standard error 0.00328 |
| polya returned | 1 D, 20 steps | simulated 0.82220, exact 0.82380, standard error 0.00269 |
| polya returned | 1 D, 60 steps | simulated 0.89525, exact 0.89742, standard error 0.00215 |
| polya returned | 1 D, 200 steps | simulated 0.94370, exact 0.94365, standard error 0.00163 |
| polya returned | 1 D, 600 steps | simulated 0.96635, exact 0.96744, standard error 0.00125 |
| polya returned | 1 D, 1200 steps | simulated 0.97660, exact 0.97697, standard error 0.00106 |
| polya returned | 1 D, 2000 steps | simulated 0.98220, exact 0.98216, standard error 0.00094 |
| polya visits | 1 D, 2000 steps | 35.695861 |
| polya returned | 2 D, 2 steps | simulated 0.24695, exact 0.25000, standard error 0.00306 |
| polya returned | 2 D, 6 steps | simulated 0.37080, exact 0.37109, standard error 0.00342 |
| polya returned | 2 D, 20 steps | simulated 0.48440, exact 0.47960, standard error 0.00353 |
| polya returned | 2 D, 60 steps | simulated 0.55350, exact 0.55462, standard error 0.00351 |
| polya returned | 2 D, 200 steps | simulated 0.61985, exact 0.61696, standard error 0.00344 |
| polya returned | 2 D, 600 steps | simulated 0.65240, exact 0.66093, standard error 0.00335 |
| polya returned | 2 D, 1200 steps | simulated 0.68655, exact 0.68399, standard error 0.00329 |
| polya returned | 2 D, 2000 steps | simulated 0.69680, exact 0.69912, standard error 0.00324 |
| polya visits | 2 D, 2000 steps | 3.265321 |
| polya returned | 3 D, 2 steps | simulated 0.16535, exact 0.16667, standard error 0.00264 |
| polya returned | 3 D, 6 steps | simulated 0.23120, exact 0.22968, standard error 0.00297 |
| polya returned | 3 D, 20 steps | simulated 0.27455, exact 0.27744, standard error 0.00317 |
| polya returned | 3 D, 60 steps | simulated 0.30200, exact 0.30370, standard error 0.00325 |
| polya returned | 3 D, 200 steps | simulated 0.32300, exact 0.32028, standard error 0.00330 |
| polya returned | 3 D, 600 steps | simulated 0.33005, exact 0.32883, standard error 0.00332 |
| polya returned | 3 D, 1200 steps | simulated 0.33225, exact 0.33226, standard error 0.00333 |
| polya returned | 3 D, 2000 steps | simulated 0.33770, exact 0.33412, standard error 0.00334 |
| polya visits | 3 D, 2000 steps | 1.501637 |
| polya 3d | without a limit on the steps | visits 1.516386059, return probability 0.340537330 |
