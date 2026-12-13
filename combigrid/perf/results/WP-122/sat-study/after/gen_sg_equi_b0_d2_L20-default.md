A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d2/L20 | call | 2.83ms | 2.81ms | 1.008 | [1.002, 1.015] | faster |

Sum of medians (call, common cases): A = 2.83ms, B = 2.81ms, saved = 21.13us (1.008x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.3%, 0.3%, 0.3%, 0.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
