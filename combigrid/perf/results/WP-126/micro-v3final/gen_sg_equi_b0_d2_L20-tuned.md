A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d2/L20 | call | 2.83ms | 2.82ms | 1.003 | [0.996, 1.011] | ~ (noise) |

Sum of medians (call, common cases): A = 2.83ms, B = 2.82ms, saved = 12.11us (1.004x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.1%, 0.1%, 0.3%, 0.0%
Round durations (s): 0, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
