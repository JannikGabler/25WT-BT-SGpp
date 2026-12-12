A/B `micro`: A=`WP-126-before` B=`WP-126-v2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d100/n22033 | call | 14.95ms | 16.22ms | 0.939 | [0.917, 0.962] | SLOWER |

Sum of medians (call, common cases): A = 14.95ms, B = 16.22ms, saved = -1274779.9ns (0.921x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.5%, 0.3%, 0.2%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
