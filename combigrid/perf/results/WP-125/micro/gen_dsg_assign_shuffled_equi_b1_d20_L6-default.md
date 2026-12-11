A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 48.86ms | 49.03ms | 0.999 | [0.990, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 48.86ms, B = 49.03ms, saved = -175336.0ns (0.996x)
Foreign CPU load per round (other processes, share of all CPUs): 8.0%, 7.7%, 1.9%, 0.2%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
