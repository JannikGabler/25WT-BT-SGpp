A/B `micro`: A=`WP-122-before` B=`WP-122-v1`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.65ms | 4.06ms | 0.901 | [0.893, 0.910] | SLOWER |

Sum of medians (call, common cases): A = 3.65ms, B = 4.06ms, saved = -404767.3ns (0.900x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.8%, 0.1%, 0.6%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
