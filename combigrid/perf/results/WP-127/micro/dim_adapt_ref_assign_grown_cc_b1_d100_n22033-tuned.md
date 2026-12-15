A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_grown/cc/b1/d100/n22033 | call | 15.70ms | 8.12ms | 1.940 | [1.922, 1.959] | faster |

Sum of medians (call, common cases): A = 15.70ms, B = 8.12ms, saved = 7.59ms (1.934x)
Foreign CPU load per round (other processes, share of all CPUs): 1.2%, 0.3%, 0.3%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
