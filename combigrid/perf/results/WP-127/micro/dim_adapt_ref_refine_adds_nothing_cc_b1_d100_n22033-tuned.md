A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.94ms | 7.96ms | 0.999 | [0.995, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 7.94ms, B = 7.96ms, saved = -14701.4ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.4%, 0.4%, 0.2%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
