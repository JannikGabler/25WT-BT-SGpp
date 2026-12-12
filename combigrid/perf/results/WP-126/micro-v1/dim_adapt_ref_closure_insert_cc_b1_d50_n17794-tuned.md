A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 10.05ms | 10.40ms | 0.967 | [0.952, 0.983] | SLOWER |

Sum of medians (call, common cases): A = 10.05ms, B = 10.40ms, saved = -351823.6ns (0.966x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.0%, 0.1%, 0.8%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
