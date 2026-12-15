A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 53.99ms | 54.93ms | 0.959 | [0.940, 0.979] | SLOWER |

Sum of medians (call, common cases): A = 53.99ms, B = 54.93ms, saved = -945785.5ns (0.983x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 2.5%, 0.6%, 0.5%, 0.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
