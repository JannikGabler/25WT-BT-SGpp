A/B `micro`: A=`WP-122-before` B=`WP-122-v8`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 28.90ms | 28.80ms | 1.003 | [0.990, 1.016] | ~ (noise) |

Sum of medians (call, common cases): A = 28.90ms, B = 28.80ms, saved = 100.10us (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.3%, 0.2%, 0.2%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
