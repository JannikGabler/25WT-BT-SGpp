A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 11.52ms | 11.46ms | 1.005 | [0.994, 1.016] | ~ (noise) |

Sum of medians (call, common cases): A = 11.52ms, B = 11.46ms, saved = 59.91us (1.005x)
Foreign CPU load per round (other processes, share of all CPUs): 1.7%, 0.1%, 0.4%, 0.2%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
