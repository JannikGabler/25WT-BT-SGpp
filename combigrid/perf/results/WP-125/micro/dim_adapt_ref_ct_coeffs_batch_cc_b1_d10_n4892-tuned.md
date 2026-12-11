A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.36ms | 2.37ms | 1.005 | [0.990, 1.019] | ~ (noise) |

Sum of medians (call, common cases): A = 2.36ms, B = 2.37ms, saved = -4239.4ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.4%, 0.0%, 0.3%, 0.9%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
