A/B `micro`: A=`WP-122-before` B=`WP-122-v2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.66ms | 4.62ms | 0.794 | [0.787, 0.802] | SLOWER |

Sum of medians (call, common cases): A = 3.66ms, B = 4.62ms, saved = -956277.5ns (0.793x)
Foreign CPU load per round (other processes, share of all CPUs): 1.3%, 0.3%, 0.6%, 0.2%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
