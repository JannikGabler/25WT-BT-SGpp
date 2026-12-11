A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 82.02ms | 80.61ms | 1.018 | [1.008, 1.028] | faster |

Sum of medians (call, common cases): A = 82.02ms, B = 80.61ms, saved = 1.40ms (1.017x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.3%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
