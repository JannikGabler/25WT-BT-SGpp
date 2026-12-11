A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 33.16ms | 32.83ms | 1.005 | [0.999, 1.010] | ~ (noise) |

Sum of medians (call, common cases): A = 33.16ms, B = 32.83ms, saved = 324.03us (1.010x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.3%, 0.2%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
