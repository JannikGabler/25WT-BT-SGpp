A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 47.33ms | 47.81ms | 0.991 | [0.986, 0.997] | SLOWER |

Sum of medians (call, common cases): A = 47.33ms, B = 47.81ms, saved = -471355.5ns (0.990x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.5%, 0.6%, 2.5%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 5s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
