A/B `micro`: A=`WP-95-after` B=`rp-7`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 66.46ms | 54.81ms | 1.214 | [1.199, 1.228] | faster |

Sum of medians (call, common cases): A = 66.46ms, B = 54.81ms, saved = 11.65ms (1.213x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.9%, 0.9%, 0.9%, 0.6%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
