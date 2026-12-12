A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b1/d10/L7 | call | 1.50ms | 1.47ms | 1.017 | [1.009, 1.025] | faster |

Sum of medians (call, common cases): A = 1.50ms, B = 1.47ms, saved = 25.85us (1.018x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.0%, 0.4%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
