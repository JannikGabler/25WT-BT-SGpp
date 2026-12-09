A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d100/n22033 | call | 540.38us | 541.27us | 1.002 | [0.966, 1.041] | ~ (noise) |

Sum of medians (call, common cases): A = 540.38us, B = 541.27us, saved = -888.9ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 1.8%, 0.7%, 0.2%, 0.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
