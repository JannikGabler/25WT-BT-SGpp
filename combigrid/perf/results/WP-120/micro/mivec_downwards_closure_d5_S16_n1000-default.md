A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d5/S16/n1000 | call | 505.79us | 485.80us | 1.041 | [1.032, 1.050] | faster |

Sum of medians (call, common cases): A = 505.79us, B = 485.80us, saved = 20.00us (1.041x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.3%, 0.2%, 0.2%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
