A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.71ms | 11.02ms | 0.885 | [0.874, 0.896] | SLOWER |

Sum of medians (call, common cases): A = 9.71ms, B = 11.02ms, saved = -1315765.5ns (0.881x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.1%, 0.2%, 0.4%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
