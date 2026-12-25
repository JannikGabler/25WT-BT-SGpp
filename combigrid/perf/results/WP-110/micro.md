A/B `micro`: A=`WP-110-before` B=`WP-110-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.62ms | 14.96ms | 0.983 | [0.964, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.18ms | 7.10ms | 1.004 | [0.992, 1.017] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.36ms | 2.36ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 71.35ms | 70.54ms | 1.011 | [1.007, 1.015] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.81ms | 32.73ms | 1.005 | [1.000, 1.009] | faster |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 19.68ms | 19.73ms | 0.995 | [0.978, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 119.56ms | 118.64ms | 1.008 | [1.000, 1.016] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 65.08ms | 64.41ms | 1.009 | [1.002, 1.016] | faster |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 38.75ms | 38.73ms | 1.000 | [0.996, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 371.37ms, B = 369.20ms, saved = 2.17ms (1.006x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 5, 5, 5, 6, 5 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 27s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
