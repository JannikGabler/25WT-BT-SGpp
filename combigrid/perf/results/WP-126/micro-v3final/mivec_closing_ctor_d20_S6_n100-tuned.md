A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d20/S6/n100 | call | 36.96us | 33.38us | 1.108 | [1.097, 1.119] | faster |

Sum of medians (call, common cases): A = 36.96us, B = 33.38us, saved = 3.58us (1.107x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.1%, 0.1%, 0.8%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
