A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20 | call | 68.21ms | 68.32ms | 0.998 | [0.995, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 68.21ms, B = 68.32ms, saved = -113002.0ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.1%, 0.2%, 0.5%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
