A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b1/d20/L5 | call | 4.63ms | 4.42ms | 1.048 | [1.039, 1.057] | faster |

Sum of medians (call, common cases): A = 4.63ms, B = 4.42ms, saved = 205.46us (1.046x)
Foreign CPU load per round (other processes, share of all CPUs): 1.2%, 0.2%, 0.3%, 0.2%, 0.3%
Round durations (s): 0, 0, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
