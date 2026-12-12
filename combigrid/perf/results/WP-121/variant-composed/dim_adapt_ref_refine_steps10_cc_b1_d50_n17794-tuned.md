A/B `micro`: A=`WP-121-after` B=`WP-121-composed`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 81.43ms | 78.87ms | 1.030 | [1.023, 1.037] | faster |

Sum of medians (call, common cases): A = 81.43ms, B = 78.87ms, saved = 2.57ms (1.033x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.4%, 0.2%, 0.1%, 0.4%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
