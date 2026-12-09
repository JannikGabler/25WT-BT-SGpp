A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct/cc/b1/d10/n4892 | call | 1.70ms | 1.86ms | 0.910 | [0.904, 0.917] | SLOWER |

Sum of medians (call, common cases): A = 1.70ms, B = 1.86ms, saved = -162285.0ns (0.913x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.3%, 1.0%, 0.9%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
