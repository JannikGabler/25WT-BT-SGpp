A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 12.94ms | 12.70ms | 1.017 | [1.005, 1.030] | faster |

Sum of medians (call, common cases): A = 12.94ms, B = 12.70ms, saved = 239.69us (1.019x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.5%, 3.3%, 0.7%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
