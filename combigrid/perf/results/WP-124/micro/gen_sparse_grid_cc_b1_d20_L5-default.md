A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 4.62ms | 4.63ms | 0.999 | [0.989, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 4.62ms, B = 4.63ms, saved = -1804.7ns (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.0%, 0.2%, 0.3%, 0.0%
Round durations (s): 1, 1, 1, 1, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
