A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 23.59ms | 23.47ms | 1.004 | [0.990, 1.019] | ~ (noise) |

Sum of medians (call, common cases): A = 23.59ms, B = 23.47ms, saved = 123.80us (1.005x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.2%, 0.3%, 0.1%, 0.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
