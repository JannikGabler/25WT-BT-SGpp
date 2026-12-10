A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d15/L7 | call | 11.59ms | 12.69ms | 0.911 | [0.900, 0.923] | SLOWER |

Sum of medians (call, common cases): A = 11.59ms, B = 12.69ms, saved = -1097537.9ns (0.913x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.1%, 0.4%, 0.1%, 0.4%
Round durations (s): 0, 1, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
