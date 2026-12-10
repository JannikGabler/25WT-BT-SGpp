A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 16.34ms | 11.25ms | 1.450 | [1.440, 1.460] | faster |

Sum of medians (call, common cases): A = 16.34ms, B = 11.25ms, saved = 5.09ms (1.452x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.4%, 0.1%, 0.2%, 0.6%
Round durations (s): 1, 1, 1, 1, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
