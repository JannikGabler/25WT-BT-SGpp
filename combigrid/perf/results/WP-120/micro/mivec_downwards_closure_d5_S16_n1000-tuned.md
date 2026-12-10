A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d5/S16/n1000 | call | 324.96us | 301.45us | 1.066 | [1.041, 1.092] | faster |

Sum of medians (call, common cases): A = 324.96us, B = 301.45us, saved = 23.51us (1.078x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.2%, 0.3%, 0.8%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
