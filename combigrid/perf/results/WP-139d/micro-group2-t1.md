A/B `micro`: A=`WP-139d-before` B=`WP-139d-g2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 7.22ms | 6.38ms | 1.134 | [1.129, 1.139] | faster |
| micro/gen/complete_closure/d6/L12 | call | 375.46us | 392.32us | 0.958 | [0.955, 0.962] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.97ms | 14.74ms | 1.006 | [0.980, 1.032] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.21ms | 7.23ms | 0.992 | [0.982, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.38ms | 2.41ms | 0.990 | [0.986, 0.994] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 75.14ms | 65.34ms | 1.148 | [1.141, 1.155] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.53ms | 32.63ms | 0.997 | [0.989, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 19.56ms | 19.61ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 117.90ms | 117.88ms | 1.002 | [0.997, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 64.49ms | 64.68ms | 0.997 | [0.991, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 38.89ms | 38.43ms | 1.004 | [0.996, 1.013] | ~ (noise) |

Sum of medians (call, common cases): A = 380.67ms, B = 369.73ms, saved = 10.94ms (1.030x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 6, 6, 6, 6, 6 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 32s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
