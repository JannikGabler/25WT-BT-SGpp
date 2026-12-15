A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 7.38ms | 7.30ms | 1.003 | [0.949, 1.060] | ~ (noise) |

Sum of medians (call, common cases): A = 7.38ms, B = 7.30ms, saved = 84.25us (1.012x)
Foreign CPU load per round (other processes, share of all CPUs): 1.3%, 0.1%, 1.0%, 0.5%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
