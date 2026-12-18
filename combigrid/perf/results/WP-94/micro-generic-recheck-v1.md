A/B `micro`: A=`WP-94-before` B=`WP-94-after`, 1 thread(s), 8 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.63us | 243.33us | 1.001 | [0.986, 1.015] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.55us | 69.62us | 0.998 | [0.995, 1.000] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 1.11ms | 0.980 | [0.938, 1.023] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.61ms | 18.55ms | 1.005 | [0.999, 1.011] | ~ (noise) |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 291.58us | 294.60us | 0.988 | [0.983, 0.993] | SLOWER |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 306.62us | 308.79us | 0.994 | [0.990, 0.999] | SLOWER |
| micro/interp/barycentric_1d/generic/n9 | call | 834.2ns | 827.3ns | 1.003 | [0.995, 1.012] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.46us | 37.61us | 0.996 | [0.990, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 20.67ms, B = 20.62ms, saved = 49.16us (1.002x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.2%, 0.2%, 0.2%, 0.3%, 0.2%, 0.2%
Round durations (s): 3, 3, 3, 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 28s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
