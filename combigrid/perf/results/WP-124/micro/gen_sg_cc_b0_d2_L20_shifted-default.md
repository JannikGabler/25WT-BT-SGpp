A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 170.27ms | 170.28ms | 1.000 | [0.995, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 170.27ms, B = 170.28ms, saved = -6984.5ns (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.4%, 0.1%, 0.2%
Round durations (s): 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 9s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
