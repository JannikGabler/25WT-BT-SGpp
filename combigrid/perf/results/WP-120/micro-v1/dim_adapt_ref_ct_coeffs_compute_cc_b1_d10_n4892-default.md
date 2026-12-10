A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/ct_coeffs_compute/cc/b1/d10/n4892 | call | 4.76ms | 4.62ms | 1.032 | [1.023, 1.041] | faster |

Sum of medians (call, common cases): A = 4.76ms, B = 4.62ms, saved = 138.72us (1.030x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.1%, 0.3%, 0.4%
Round durations (s): 1, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
