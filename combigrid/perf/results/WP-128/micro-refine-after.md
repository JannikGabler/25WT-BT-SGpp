A/B `micro`: A=`WP-128-before` B=`WP-128-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.92ms | 8.03ms | 0.990 | [0.979, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.97ms | 15.06ms | 0.991 | [0.966, 1.017] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 760.10us | 756.86us | 1.002 | [0.984, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 36.43ms | 39.02ms | 0.936 | [0.921, 0.953] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 66.69ms | 70.82ms | 0.942 | [0.937, 0.948] | SLOWER |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.90ms | 4.90ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 79.89ms | 79.34ms | 1.003 | [0.985, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.69ms | 121.36ms | 1.004 | [1.000, 1.009] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.94ms | 7.96ms | 0.995 | [0.988, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 341.18ms, B = 347.24ms, saved = -6061838.6ns (0.983x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 5, 5, 5, 5, 5 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 27s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
