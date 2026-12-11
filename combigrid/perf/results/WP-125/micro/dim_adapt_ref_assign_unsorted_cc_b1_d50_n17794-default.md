A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d50/n17794 | call | 5.66ms | 5.66ms | 1.001 | [0.992, 1.011] | ~ (noise) |

Sum of medians (call, common cases): A = 5.66ms, B = 5.66ms, saved = -5461.6ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.2%, 0.3%, 0.3%, 0.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
