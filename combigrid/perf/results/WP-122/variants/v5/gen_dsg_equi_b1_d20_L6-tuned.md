A/B `micro`: A=`WP-122-before` B=`WP-122-v5`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.57ms | 16.73ms | 0.994 | [0.984, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 16.57ms, B = 16.73ms, saved = -162513.8ns (0.990x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.1%, 0.6%, 0.2%, 0.3%
Round durations (s): 0, 1, 0, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
