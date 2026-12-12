A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/ct_coeffs_compute/cc/b1/d50/n17794 | call | 160.86ms | 29.81ms | 5.396 | [5.333, 5.461] | faster |

Sum of medians (call, common cases): A = 160.86ms, B = 29.81ms, saved = 131.05ms (5.397x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.1%, 0.1%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 5s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
