A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_sorted/cc/b1/d50/n17794 | call | 1.98ms | 2.10ms | 0.947 | [0.927, 0.967] | SLOWER |

Sum of medians (call, common cases): A = 1.98ms, B = 2.10ms, saved = -120332.2ns (0.943x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.4%, 0.5%, 0.4%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
