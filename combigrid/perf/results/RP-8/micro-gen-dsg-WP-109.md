A/B `micro`: A=`WP-109-before` B=`WP-109-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.51ms | 16.56ms | 0.999 | [0.989, 1.008] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.91ms | 9.99ms | 0.979 | [0.945, 1.015] | ~ (noise) |

Sum of medians (call, common cases): A = 26.42ms, B = 26.55ms, saved = -132828.5ns (0.995x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 6s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
