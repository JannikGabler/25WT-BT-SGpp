A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d10/S12/n1000 | call | 1.55ms | 1.55ms | 0.999 | [0.984, 1.014] | ~ (noise) |

Sum of medians (call, common cases): A = 1.55ms, B = 1.55ms, saved = -1009.0ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.4%, 0.0%, 0.3%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
