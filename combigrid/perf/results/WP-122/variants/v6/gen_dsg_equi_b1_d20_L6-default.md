A/B `micro`: A=`WP-122-before` B=`WP-122-v6`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.60ms | 16.58ms | 1.003 | [0.998, 1.009] | ~ (noise) |

Sum of medians (call, common cases): A = 16.60ms, B = 16.58ms, saved = 20.99us (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.2%, 0.4%, 0.3%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
