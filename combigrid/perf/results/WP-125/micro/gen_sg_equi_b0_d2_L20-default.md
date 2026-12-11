A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d2/L20 | call | 2.81ms | 2.80ms | 0.995 | [0.979, 1.012] | ~ (noise) |

Sum of medians (call, common cases): A = 2.81ms, B = 2.80ms, saved = 12.07us (1.004x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 1.2%, 0.2%, 0.1%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
