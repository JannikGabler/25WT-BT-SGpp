A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d5/S16/n1000 | call | 323.91us | 309.72us | 1.037 | [1.017, 1.059] | faster |

Sum of medians (call, common cases): A = 323.91us, B = 309.72us, saved = 14.19us (1.046x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.2%, 0.1%, 0.4%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
