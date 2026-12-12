A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d100/n22033 | call | 14.93ms | 15.95ms | 0.943 | [0.934, 0.952] | SLOWER |

Sum of medians (call, common cases): A = 14.93ms, B = 15.95ms, saved = -1023343.0ns (0.936x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
