A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_grown/cc/b1/d10/n4892 | call | 640.55us | 463.91us | 1.384 | [1.371, 1.398] | faster |

Sum of medians (call, common cases): A = 640.55us, B = 463.91us, saved = 176.65us (1.381x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.5%, 1.2%, 0.1%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
