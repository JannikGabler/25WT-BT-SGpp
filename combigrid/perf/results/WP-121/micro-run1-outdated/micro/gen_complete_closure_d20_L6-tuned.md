A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 9.46ms | 9.04ms | 1.046 | [1.040, 1.052] | faster |

Sum of medians (call, common cases): A = 9.46ms, B = 9.04ms, saved = 415.76us (1.046x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.5%, 0.4%, 0.5%
Round durations (s): 0, 0, 0, 0, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
