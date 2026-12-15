A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 158.76ms | 121.95ms | 1.300 | [1.288, 1.312] | faster |

Sum of medians (call, common cases): A = 158.76ms, B = 121.95ms, saved = 36.82ms (1.302x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 1.6%, 0.5%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 6s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
