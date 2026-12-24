A/B `micro`: A=`WP-139d-before` B=`WP-139d-proto`, 1 thread(s), 4 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.17ms | 15.44ms | 0.980 | [0.964, 0.996] | SLOWER |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.40ms | 7.57ms | 0.982 | [0.943, 1.023] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.89ms | 3.05ms | 0.946 | [0.941, 0.950] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 78.97ms | 82.83ms | 0.956 | [0.952, 0.961] | SLOWER |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 35.40ms | 35.85ms | 0.989 | [0.977, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 21.04ms | 21.68ms | 0.972 | [0.967, 0.976] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 148.34ms | 149.73ms | 0.990 | [0.984, 0.995] | SLOWER |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 66.74ms | 67.33ms | 0.991 | [0.981, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 39.43ms | 39.55ms | 0.996 | [0.989, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 415.38ms, B = 423.04ms, saved = -7653782.4ns (0.982x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.1%
Round durations (s): 9, 9, 9, 9 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 35s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
