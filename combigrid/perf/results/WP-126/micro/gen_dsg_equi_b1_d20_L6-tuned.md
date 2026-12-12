A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d20/L6 | call | 19.00ms | 16.45ms | 1.162 | [1.127, 1.198] | faster |

Sum of medians (call, common cases): A = 19.00ms, B = 16.45ms, saved = 2.55ms (1.155x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.2%, 1.0%, 0.3%, 0.4%
Round durations (s): 1, 0, 0, 0, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
