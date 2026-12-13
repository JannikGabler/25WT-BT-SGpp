A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 7.28ms | 7.26ms | 0.998 | [0.989, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 7.28ms, B = 7.26ms, saved = 13.68us (1.002x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.2%, 0.0%, 0.5%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
