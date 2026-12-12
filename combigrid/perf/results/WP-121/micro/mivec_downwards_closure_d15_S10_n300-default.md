A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d15/S10/n300 | call | 558.45us | 557.86us | 1.002 | [0.997, 1.007] | ~ (noise) |

Sum of medians (call, common cases): A = 558.45us, B = 557.86us, saved = 594.0ns (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.4%, 0.1%, 0.2%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
