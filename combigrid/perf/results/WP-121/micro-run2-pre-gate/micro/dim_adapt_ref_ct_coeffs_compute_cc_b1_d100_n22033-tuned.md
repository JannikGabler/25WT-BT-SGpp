A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/ct_coeffs_compute/cc/b1/d100/n22033 | call | 658.77ms | 80.36ms | 8.213 | [8.130, 8.296] | faster |

Sum of medians (call, common cases): A = 658.77ms, B = 80.36ms, saved = 578.41ms (8.197x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.2%, 0.2%, 0.2%
Round durations (s): 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 16s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
