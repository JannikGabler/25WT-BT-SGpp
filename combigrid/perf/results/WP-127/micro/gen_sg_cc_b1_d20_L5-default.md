A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b1/d20/L5 | call | 3.68ms | 3.66ms | 1.029 | [0.952, 1.112] | ~ (noise) |

Sum of medians (call, common cases): A = 3.68ms, B = 3.66ms, saved = 22.82us (1.006x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.1%, 0.2%, 0.1%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
