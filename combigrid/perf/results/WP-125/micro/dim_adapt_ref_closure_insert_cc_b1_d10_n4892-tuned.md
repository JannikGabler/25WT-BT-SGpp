A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.37ms | 2.40ms | 0.990 | [0.984, 0.996] | SLOWER |

Sum of medians (call, common cases): A = 2.37ms, B = 2.40ms, saved = -23646.7ns (0.990x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.0%, 0.3%, 0.0%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
