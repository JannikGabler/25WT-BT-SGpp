A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 17.94ms | 11.48ms | 1.562 | [1.554, 1.570] | faster |

Sum of medians (call, common cases): A = 17.94ms, B = 11.48ms, saved = 6.45ms (1.562x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.5%, 0.2%, 0.5%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
