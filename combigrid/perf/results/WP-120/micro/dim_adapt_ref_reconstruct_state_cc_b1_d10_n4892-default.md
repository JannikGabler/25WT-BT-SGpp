A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct_state/cc/b1/d10/n4892 | call | 1.33ms | 1.35ms | 0.988 | [0.980, 0.996] | SLOWER |

Sum of medians (call, common cases): A = 1.33ms, B = 1.35ms, saved = -16849.1ns (0.988x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.5%, 0.0%, 0.9%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
