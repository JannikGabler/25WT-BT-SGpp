A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 168.91ms | 169.01ms | 1.001 | [0.995, 1.007] | ~ (noise) |

Sum of medians (call, common cases): A = 168.91ms, B = 169.01ms, saved = -100047.0ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 1.8%, 0.3%, 0.3%, 1.8%, 0.2%
Round durations (s): 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 9s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
