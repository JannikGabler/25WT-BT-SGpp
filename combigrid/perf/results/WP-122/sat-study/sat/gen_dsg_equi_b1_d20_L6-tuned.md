A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.45ms | 18.60ms | 0.884 | [0.879, 0.890] | SLOWER |

Sum of medians (call, common cases): A = 16.45ms, B = 18.60ms, saved = -2147433.5ns (0.885x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.1%, 0.3%, 0.3%, 0.1%
Round durations (s): 0, 1, 0, 1, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
