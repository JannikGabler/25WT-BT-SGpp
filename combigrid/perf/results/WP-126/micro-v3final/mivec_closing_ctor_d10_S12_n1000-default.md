A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d10/S12/n1000 | call | 5.54ms | 5.45ms | 1.016 | [1.010, 1.023] | faster |

Sum of medians (call, common cases): A = 5.54ms, B = 5.45ms, saved = 92.32us (1.017x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.5%, 0.6%, 0.3%, 0.9%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
