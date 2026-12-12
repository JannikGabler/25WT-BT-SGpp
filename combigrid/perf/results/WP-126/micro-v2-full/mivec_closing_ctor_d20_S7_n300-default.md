A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d20/S7/n300 | call | 242.68us | 217.53us | 1.115 | [1.105, 1.124] | faster |

Sum of medians (call, common cases): A = 242.68us, B = 217.53us, saved = 25.15us (1.116x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.8%, 0.3%, 0.1%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
