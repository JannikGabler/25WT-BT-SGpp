A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d6/L12 | call | 369.14us | 371.12us | 0.988 | [0.950, 1.027] | ~ (noise) |

Sum of medians (call, common cases): A = 369.14us, B = 371.12us, saved = -1972.7ns (0.995x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.4%, 0.1%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
