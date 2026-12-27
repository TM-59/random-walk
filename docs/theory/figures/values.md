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
| ruin | p = 0.55, 2 of 20 coins | ruined 0.66535, formula 0.66334; rounds 47.607, formula 47.333 |
| ruin | p = 0.55, 4 of 20 coins | ruined 0.43625, formula 0.43797; rounds 72.302, formula 72.406 |
| ruin | p = 0.55, 6 of 20 coins | ruined 0.28315, formula 0.28710; rounds 81.902, formula 82.580 |
| ruin | p = 0.55, 8 of 20 coins | ruined 0.18585, formula 0.18611; rounds 82.161, formula 82.778 |
| ruin | p = 0.55, 10 of 20 coins | ruined 0.11520, formula 0.11850; rounds 76.867, formula 76.300 |
| ruin | p = 0.55, 12 of 20 coins | ruined 0.07575, formula 0.07324; rounds 65.125, formula 65.351 |
| ruin | p = 0.55, 14 of 20 coins | ruined 0.04045, formula 0.04295; rounds 51.827, formula 51.411 |
| ruin | p = 0.55, 16 of 20 coins | ruined 0.02310, formula 0.02267; rounds 35.509, formula 35.467 |
| ruin | p = 0.55, 18 of 20 coins | ruined 0.00890, formula 0.00909; rounds 18.657, formula 18.182 |
| ruin | p = 0.5, 2 of 20 coins | ruined 0.89635, formula 0.90000; rounds 36.240, formula 36.000 |
| ruin | p = 0.5, 4 of 20 coins | ruined 0.80120, formula 0.80000; rounds 62.860, formula 64.000 |
| ruin | p = 0.5, 6 of 20 coins | ruined 0.70325, formula 0.70000; rounds 83.684, formula 84.000 |
| ruin | p = 0.5, 8 of 20 coins | ruined 0.59970, formula 0.60000; rounds 97.668, formula 96.000 |
| ruin | p = 0.5, 10 of 20 coins | ruined 0.49900, formula 0.50000; rounds 99.221, formula 100.000 |
| ruin | p = 0.5, 12 of 20 coins | ruined 0.40180, formula 0.40000; rounds 97.013, formula 96.000 |
| ruin | p = 0.5, 14 of 20 coins | ruined 0.30230, formula 0.30000; rounds 83.792, formula 84.000 |
| ruin | p = 0.5, 16 of 20 coins | ruined 0.19805, formula 0.20000; rounds 64.094, formula 64.000 |
| ruin | p = 0.5, 18 of 20 coins | ruined 0.10135, formula 0.10000; rounds 36.111, formula 36.000 |
| ruin | p = 9/19, 2 of 20 coins | ruined 0.96990, formula 0.96754; rounds 25.792, formula 25.663 |
| ruin | p = 9/19, 4 of 20 coins | ruined 0.92895, formula 0.92745; rounds 48.007, formula 48.433 |
| ruin | p = 9/19, 6 of 20 coins | ruined 0.87765, formula 0.87797; rounds 68.168, formula 67.630 |
| ruin | p = 9/19, 8 of 20 coins | ruined 0.81705, formula 0.81688; rounds 82.401, formula 82.416 |
| ruin | p = 9/19, 10 of 20 coins | ruined 0.74515, formula 0.74147; rounds 91.907, formula 91.757 |
| ruin | p = 9/19, 12 of 20 coins | ruined 0.65645, formula 0.64836; rounds 95.114, formula 94.376 |
| ruin | p = 9/19, 14 of 20 coins | ruined 0.53405, formula 0.53341; rounds 89.577, formula 88.695 |
| ruin | p = 9/19, 16 of 20 coins | ruined 0.39020, formula 0.39150; rounds 72.766, formula 72.769 |
| ruin | p = 9/19, 18 of 20 coins | ruined 0.21720, formula 0.21630; rounds 44.431, formula 44.193 |
| ruin | p = 0.4, 2 of 20 coins | ruined 0.99955, formula 0.99962; rounds 10.143, formula 9.962 |
| ruin | p = 0.4, 4 of 20 coins | ruined 0.99895, formula 0.99878; rounds 19.752, formula 19.878 |
| ruin | p = 0.4, 6 of 20 coins | ruined 0.99680, formula 0.99687; rounds 29.916, formula 29.687 |
| ruin | p = 0.4, 8 of 20 coins | ruined 0.99270, formula 0.99259; rounds 39.323, formula 39.259 |
| ruin | p = 0.4, 10 of 20 coins | ruined 0.98155, formula 0.98295; rounds 48.492, formula 48.295 |
| ruin | p = 0.4, 12 of 20 coins | ruined 0.96265, formula 0.96127; rounds 56.316, formula 56.127 |
| ruin | p = 0.4, 14 of 20 coins | ruined 0.91360, formula 0.91248; rounds 61.501, formula 61.248 |
| ruin | p = 0.4, 16 of 20 coins | ruined 0.80400, formula 0.80271; rounds 60.323, formula 60.271 |
| ruin | p = 0.4, 18 of 20 coins | ruined 0.55995, formula 0.55572; rounds 46.047, formula 45.572 |
| markov stationary | urn, 0 balls on the left | pi 0.000977, time share 0.000950 |
| markov stationary | urn, 1 balls on the left | pi 0.009766, time share 0.010320 |
| markov stationary | urn, 2 balls on the left | pi 0.043945, time share 0.044900 |
| markov stationary | urn, 3 balls on the left | pi 0.117188, time share 0.118110 |
| markov stationary | urn, 4 balls on the left | pi 0.205078, time share 0.204160 |
| markov stationary | urn, 5 balls on the left | pi 0.246094, time share 0.243170 |
| markov stationary | urn, 6 balls on the left | pi 0.205078, time share 0.203410 |
| markov stationary | urn, 7 balls on the left | pi 0.117188, time share 0.116610 |
| markov stationary | urn, 8 balls on the left | pi 0.043945, time share 0.046940 |
| markov stationary | urn, 9 balls on the left | pi 0.009766, time share 0.010350 |
| markov stationary | urn, 10 balls on the left | pi 0.000977, time share 0.001080 |
| markov rate | two states, factor 0.6 | second eigenvalue 0.6000000000 |
| markov rate | ring of 7, factor 0.8117 | second eigenvalue 0.8117449009 |
| markov rate | urn with 10 balls, factor 0.9 | second eigenvalue 0.9000000000 |
| markov rate | two states, t = 1 | simulated distance 0.150138, theory 0.150000 |
| markov rate | two states, t = 2 | simulated distance 0.090012, theory 0.090000 |
| markov rate | two states, t = 3 | simulated distance 0.053967, theory 0.054000 |
| markov rate | two states, t = 4 | simulated distance 0.032470, theory 0.032400 |
| markov rate | two states, t = 5 | simulated distance 0.019758, theory 0.019440 |
| markov rate | two states, t = 6 | simulated distance 0.011397, theory 0.011664 |
| markov rate | two states, t = 7 | simulated distance 0.007204, theory 0.006998 |
| markov rate | two states, t = 8 | simulated distance 0.004541, theory 0.004199 |
| markov rate | two states, t = 9 | simulated distance 0.001027, theory 0.002519 |
| markov rate | two states, t = 10 | simulated distance 0.001365, theory 0.001512 |
| markov variance | n = 1 | n Var = 0.1853, formula 0.1875 |
| markov variance | n = 3 | n Var = 0.3837, formula 0.3825 |
| markov variance | n = 10 | n Var = 0.6037, formula 0.6102 |
| markov variance | n = 32 | n Var = 0.6876, formula 0.7061 |
| markov variance | n = 100 | n Var = 0.7506, formula 0.7359 |
| markov variance | n = 316 | n Var = 0.7405, formula 0.7455 |
| markov variance | n = 1000 | n Var = 0.7188, formula 0.7486 |
| markov variance | n = 3162 | n Var = 0.7671, formula 0.7496 |
| markov variance | n = 10000 | n Var = 0.7640, formula 0.7499 |
| brownian variation | path 1, n = 2^0 | Q = 0.447137, V = 0.669 (mean 0.798) |
| brownian variation | path 1, n = 2^5 | Q = 1.112252, V = 4.512 (mean 4.514) |
| brownian variation | path 1, n = 2^10 | Q = 0.968665, V = 25.360 (mean 25.532) |
| brownian variation | path 1, n = 2^15 | Q = 0.995072, V = 143.780 (mean 144.433) |
| brownian variation | path 1, n = 2^20 | Q = 0.998316, V = 816.460 (mean 817.034) |
| brownian variation | path 2, n = 2^0 | Q = 1.256379, V = 1.121 (mean 0.798) |
| brownian variation | path 2, n = 2^5 | Q = 1.014546, V = 4.780 (mean 4.514) |
| brownian variation | path 2, n = 2^10 | Q = 1.042650, V = 25.941 (mean 25.532) |
| brownian variation | path 2, n = 2^15 | Q = 0.995566, V = 143.827 (mean 144.433) |
| brownian variation | path 2, n = 2^20 | Q = 0.998165, V = 816.432 (mean 817.034) |
| brownian variation | path 3, n = 2^0 | Q = 0.393304, V = 0.627 (mean 0.798) |
| brownian variation | path 3, n = 2^5 | Q = 1.271700, V = 5.005 (mean 4.514) |
| brownian variation | path 3, n = 2^10 | Q = 0.994581, V = 25.880 (mean 25.532) |
| brownian variation | path 3, n = 2^15 | Q = 1.004027, V = 144.677 (mean 144.433) |
| brownian variation | path 3, n = 2^20 | Q = 1.002484, V = 818.278 (mean 817.034) |
| brownian variation | path 4, n = 2^0 | Q = 1.003009, V = 1.002 (mean 0.798) |
| brownian variation | path 4, n = 2^5 | Q = 0.848619, V = 4.131 (mean 4.514) |
| brownian variation | path 4, n = 2^10 | Q = 1.057676, V = 26.476 (mean 25.532) |
| brownian variation | path 4, n = 2^15 | Q = 0.992477, V = 143.984 (mean 144.433) |
| brownian variation | path 4, n = 2^20 | Q = 1.001578, V = 817.537 (mean 817.034) |
| brownian variation | path 5, n = 2^0 | Q = 2.025360, V = 1.423 (mean 0.798) |
| brownian variation | path 5, n = 2^5 | Q = 0.903631, V = 4.230 (mean 4.514) |
| brownian variation | path 5, n = 2^10 | Q = 1.007500, V = 25.249 (mean 25.532) |
| brownian variation | path 5, n = 2^15 | Q = 0.994230, V = 144.115 (mean 144.433) |
| brownian variation | path 5, n = 2^20 | Q = 1.000592, V = 817.279 (mean 817.034) |
