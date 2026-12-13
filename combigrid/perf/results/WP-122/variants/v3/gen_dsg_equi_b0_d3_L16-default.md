A/B `micro`: A=`WP-122-before` B=`WP-122-v3`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b0/d3/L16 | call | 147.79us | 150.16us | 0.982 | [0.968, 0.996] | SLOWER |

Sum of medians (call, common cases): A = 147.79us, B = 150.16us, saved = -2367.7ns (0.984x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.9%, 0.2%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
