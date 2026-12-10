A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d100/n22033 | call | 65.36ms | 66.38ms | 0.985 | [0.976, 0.994] | SLOWER |

Sum of medians (call, common cases): A = 65.36ms, B = 66.38ms, saved = -1022227.5ns (0.985x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.5%, 0.5%, 0.3%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
