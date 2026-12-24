A/B `micro`: A=`WP-139d-before` B=`WP-139d-g2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 25.24ms | 24.21ms | 1.043 | [1.035, 1.050] | faster |
| micro/gen/complete_closure/d6/L12 | call | 858.24us | 818.46us | 1.049 | [1.045, 1.053] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.18ms | 15.31ms | 0.994 | [0.989, 0.998] | SLOWER |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.38ms | 7.41ms | 0.995 | [0.979, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.90ms | 2.90ms | 0.998 | [0.986, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 78.88ms | 80.12ms | 0.985 | [0.981, 0.988] | SLOWER |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 35.27ms | 35.25ms | 0.999 | [0.989, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 21.01ms | 21.09ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 148.52ms | 148.58ms | 0.997 | [0.991, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 66.68ms | 66.93ms | 0.996 | [0.992, 1.000] | SLOWER |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 39.54ms | 39.41ms | 1.008 | [0.989, 1.028] | ~ (noise) |

Sum of medians (call, common cases): A = 441.46ms, B = 442.05ms, saved = -589354.8ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.1%, 0.2%
Round durations (s): 7, 7, 7, 7, 7 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 35s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
