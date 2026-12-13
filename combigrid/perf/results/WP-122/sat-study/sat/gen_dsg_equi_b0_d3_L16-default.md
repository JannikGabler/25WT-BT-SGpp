A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b0/d3/L16 | call | 147.86us | 150.98us | 0.978 | [0.974, 0.982] | SLOWER |

Sum of medians (call, common cases): A = 147.86us, B = 150.98us, saved = -3112.8ns (0.979x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.2%, 0.3%, 0.0%, 0.5%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
