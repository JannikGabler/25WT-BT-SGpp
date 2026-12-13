A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 773.65us | 782.53us | 0.991 | [0.979, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 773.65us, B = 782.53us, saved = -8881.5ns (0.989x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.4%, 0.1%, 0.1%, 0.5%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
