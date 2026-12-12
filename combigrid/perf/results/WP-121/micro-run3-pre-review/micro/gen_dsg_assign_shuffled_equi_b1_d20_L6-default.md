A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 48.94ms | 49.18ms | 0.991 | [0.981, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 48.94ms, B = 49.18ms, saved = -241789.0ns (0.995x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 2.5%, 1.3%, 0.1%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
