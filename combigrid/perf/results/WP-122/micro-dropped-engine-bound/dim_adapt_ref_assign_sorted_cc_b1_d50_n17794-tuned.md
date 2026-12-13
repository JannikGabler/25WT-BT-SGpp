A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_sorted/cc/b1/d50/n17794 | call | 1.89ms | 1.92ms | 0.984 | [0.972, 0.996] | SLOWER |

Sum of medians (call, common cases): A = 1.89ms, B = 1.92ms, saved = -33281.6ns (0.983x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.3%, 0.1%, 0.3%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
