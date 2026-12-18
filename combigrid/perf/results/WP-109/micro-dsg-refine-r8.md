A/B `micro`: A=`WP-109-before` B=`WP-109-after`, 1 thread(s), 8 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 29.13ms | 28.82ms | 1.009 | [1.002, 1.015] | faster |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d50/n17794 | call | 38.75ms | 36.66ms | 1.076 | [1.062, 1.090] | faster |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d50/n17794 | call | 76.34ms | 66.15ms | 1.149 | [1.138, 1.160] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.55ms | 77.30ms | 1.014 | [1.006, 1.022] | faster |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d100/n22033 | call | 69.82ms | 77.28ms | 0.905 | [0.900, 0.910] | SLOWER |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d100/n22033 | call | 122.83ms | 121.06ms | 1.015 | [1.011, 1.018] | faster |

Sum of medians (call, common cases): A = 415.42ms, B = 407.27ms, saved = 8.15ms (1.020x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.2%, 0.1%, 0.2%, 0.2%, 0.3%, 0.2%, 0.2%
Round durations (s): 4, 4, 4, 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 33s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
