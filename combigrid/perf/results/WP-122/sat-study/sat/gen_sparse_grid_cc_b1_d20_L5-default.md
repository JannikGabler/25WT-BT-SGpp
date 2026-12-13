A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.66ms | 4.05ms | 0.903 | [0.893, 0.912] | SLOWER |

Sum of medians (call, common cases): A = 3.66ms, B = 4.05ms, saved = -389226.2ns (0.904x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.0%, 0.3%, 0.3%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
