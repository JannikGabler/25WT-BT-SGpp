A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d5/L10 | call | 198.43us | 198.91us | 0.998 | [0.990, 1.007] | ~ (noise) |

Sum of medians (call, common cases): A = 198.43us, B = 198.91us, saved = -487.3ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 7.1%, 8.6%, 14.1%, 2.6%, 0.6%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
