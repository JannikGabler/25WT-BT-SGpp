A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 747.71us | 753.71us | 0.993 | [0.972, 1.015] | ~ (noise) |

Sum of medians (call, common cases): A = 747.71us, B = 753.71us, saved = -6002.5ns (0.992x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.1%, 0.4%, 0.3%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
