A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d15/L7 | call | 12.28ms | 11.83ms | 1.040 | [1.029, 1.052] | faster |

Sum of medians (call, common cases): A = 12.28ms, B = 11.83ms, saved = 449.52us (1.038x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.4%, 0.3%, 0.1%, 0.4%
Round durations (s): 1, 1, 0, 1, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
