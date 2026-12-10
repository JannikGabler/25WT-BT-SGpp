A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d10/S10/n300 | call | 327.22us | 327.67us | 1.001 | [0.995, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 327.22us, B = 327.67us, saved = -451.8ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.2%, 0.3%, 0.1%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
