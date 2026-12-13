A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b1/d20/L5 | call | 3.67ms | 4.05ms | 0.945 | [0.853, 1.046] | ~ (noise) |

Sum of medians (call, common cases): A = 3.67ms, B = 4.05ms, saved = -377114.8ns (0.907x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.4%, 0.3%, 0.3%, 0.5%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
