A/B `micro`: A=`WP-122-before` B=`WP-122-v4`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.67ms | 3.87ms | 0.914 | [0.824, 1.013] | ~ (noise) |

Sum of medians (call, common cases): A = 3.67ms, B = 3.87ms, saved = -203343.4ns (0.947x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.7%, 0.2%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
