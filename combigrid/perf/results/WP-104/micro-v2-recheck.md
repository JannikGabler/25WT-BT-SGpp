A/B `micro`: A=`WP-104-before` B=`WP-104-after-v2`, 1 thread(s), 8 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.12ms | 44.99ms | 1.003 | [0.995, 1.012] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.22ms | 9.32ms | 0.990 | [0.984, 0.996] | SLOWER |

Sum of medians (call, common cases): A = 54.33ms, B = 54.31ms, saved = 21.81us (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.3%, 1.1%, 0.4%, 0.5%, 0.4%, 0.3%
Round durations (s): 1, 1, 1, 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 10s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
