A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d10/n4892 | call | 7.95us | 7.93us | 1.008 | [0.966, 1.052] | ~ (noise) |

Sum of medians (call, common cases): A = 7.95us, B = 7.93us, saved = 23.4ns (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.6%, 0.2%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
