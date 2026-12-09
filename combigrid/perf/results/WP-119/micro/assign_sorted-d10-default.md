A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_sorted/cc/b1/d10/n4892 | call | 205.18us | 206.12us | 0.996 | [0.990, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 205.18us, B = 206.12us, saved = -943.4ns (0.995x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 1.0%, 1.1%, 0.6%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
