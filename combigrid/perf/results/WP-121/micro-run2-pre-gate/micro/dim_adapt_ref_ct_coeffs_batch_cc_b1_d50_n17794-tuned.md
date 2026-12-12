A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.84ms | 31.27ms | 0.981 | [0.956, 1.007] | ~ (noise) |

Sum of medians (call, common cases): A = 30.84ms, B = 31.27ms, saved = -430237.2ns (0.986x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.4%, 0.2%, 0.2%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
