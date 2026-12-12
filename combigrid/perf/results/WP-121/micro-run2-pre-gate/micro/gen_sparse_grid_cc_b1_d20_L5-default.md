A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 4.63ms | 4.39ms | 1.054 | [1.044, 1.064] | faster |

Sum of medians (call, common cases): A = 4.63ms, B = 4.39ms, saved = 235.12us (1.054x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.3%, 0.1%, 0.1%, 0.1%
Round durations (s): 1, 1, 1, 1, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
