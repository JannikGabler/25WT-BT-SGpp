A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 79.55ms | 79.33ms | 1.002 | [0.999, 1.006] | ~ (noise) |

Sum of medians (call, common cases): A = 79.55ms, B = 79.33ms, saved = 220.63us (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.1%, 0.4%, 0.1%, 1.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 5s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
