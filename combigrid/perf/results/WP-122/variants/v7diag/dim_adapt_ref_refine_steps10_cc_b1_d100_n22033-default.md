A/B `micro`: A=`WP-122-before` B=`WP-122-v7diag`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 158.37ms | 197.31ms | 0.806 | [0.796, 0.816] | SLOWER |

Sum of medians (call, common cases): A = 158.37ms, B = 197.31ms, saved = -38933818.5ns (0.803x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.4%, 0.1%, 0.3%, 0.2%
Round durations (s): 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 8s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
