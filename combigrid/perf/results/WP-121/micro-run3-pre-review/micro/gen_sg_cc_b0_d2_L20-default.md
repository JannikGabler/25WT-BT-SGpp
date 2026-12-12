A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20 | call | 68.50ms | 68.89ms | 0.982 | [0.919, 1.049] | ~ (noise) |

Sum of medians (call, common cases): A = 68.50ms, B = 68.89ms, saved = -388525.0ns (0.994x)
Foreign CPU load per round (other processes, share of all CPUs): 3.7%, 6.7%, 3.7%, 2.5%, 1.9%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
