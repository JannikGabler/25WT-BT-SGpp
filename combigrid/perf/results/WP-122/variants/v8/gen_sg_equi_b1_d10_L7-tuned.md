A/B `micro`: A=`WP-122-before` B=`WP-122-v8`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b1/d10/L7 | call | 1.40ms | 1.41ms | 0.994 | [0.983, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 1.40ms, B = 1.41ms, saved = -10472.8ns (0.993x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.3%, 0.3%, 0.1%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
