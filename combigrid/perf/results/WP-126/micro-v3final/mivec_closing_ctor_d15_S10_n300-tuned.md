A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d15/S10/n300 | call | 1.03ms | 987.01us | 1.044 | [1.037, 1.051] | faster |

Sum of medians (call, common cases): A = 1.03ms, B = 987.01us, saved = 46.37us (1.047x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.7%, 0.1%, 0.5%, 0.6%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
