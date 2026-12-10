A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/ct_coeffs_compute/cc/b1/d100/n22033 | call | 660.23ms | 676.77ms | 0.975 | [0.969, 0.982] | SLOWER |

Sum of medians (call, common cases): A = 660.23ms, B = 676.77ms, saved = -16540147.0ns (0.976x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 6, 6, 6, 6, 6 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 28s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
