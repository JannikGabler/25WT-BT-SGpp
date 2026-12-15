A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_grown/cc/b1/d50/n17794 | call | 9.05ms | 5.82ms | 1.547 | [1.538, 1.556] | faster |

Sum of medians (call, common cases): A = 9.05ms, B = 5.82ms, saved = 3.23ms (1.554x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.1%, 0.1%, 0.6%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
