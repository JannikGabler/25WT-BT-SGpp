A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 29.99ms | 29.05ms | 1.030 | [1.017, 1.042] | faster |

Sum of medians (call, common cases): A = 29.99ms, B = 29.05ms, saved = 937.74us (1.032x)
Foreign CPU load per round (other processes, share of all CPUs): 1.4%, 0.6%, 0.2%, 0.5%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
