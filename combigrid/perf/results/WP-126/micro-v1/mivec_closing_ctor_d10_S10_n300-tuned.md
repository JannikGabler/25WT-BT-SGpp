A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d10/S10/n300 | call | 863.87us | 829.62us | 1.042 | [1.038, 1.046] | faster |

Sum of medians (call, common cases): A = 863.87us, B = 829.62us, saved = 34.25us (1.041x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.1%, 0.3%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
