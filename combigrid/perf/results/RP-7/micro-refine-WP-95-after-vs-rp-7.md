A/B `micro`: A=`WP-95-after` B=`rp-7`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.10ms | 8.01ms | 1.020 | [1.002, 1.039] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 16.04ms | 15.02ms | 1.064 | [1.054, 1.074] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.09ms | 7.21ms | 0.996 | [0.975, 1.017] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 763.42us | 750.35us | 1.010 | [0.987, 1.033] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d10/n4892 | call | 695.58us | 527.24us | 1.321 | [1.295, 1.348] | faster |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d10/n4892 | call | 157.19us | 137.04us | 1.148 | [1.138, 1.157] | faster |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d10/n4892 | call | 18.10us | 18.39us | 0.988 | [0.984, 0.993] | SLOWER |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.35ms | 2.36ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d10/n4892 | call | 2.07ms | 2.08ms | 0.998 | [0.989, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.34ms | 2.35ms | 0.994 | [0.979, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 37.71ms | 36.52ms | 1.029 | [1.021, 1.038] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 82.29ms | 66.69ms | 1.233 | [1.223, 1.243] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 33.31ms | 33.25ms | 1.005 | [0.990, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.93ms | 4.90ms | 1.006 | [1.003, 1.010] | faster |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d50/n17794 | call | 6.68ms | 5.91ms | 1.137 | [1.129, 1.145] | faster |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d50/n17794 | call | 1.90ms | 1.86ms | 1.018 | [0.999, 1.039] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d50/n17794 | call | 189.15us | 187.56us | 1.002 | [0.983, 1.022] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 19.91ms | 19.90ms | 1.001 | [0.989, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d50/n17794 | call | 25.91ms | 25.78ms | 1.005 | [0.998, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.30ms | 30.39ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 79.93ms | 79.10ms | 1.012 | [1.003, 1.022] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 159.21ms | 122.18ms | 1.304 | [1.297, 1.312] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 66.50ms | 54.94ms | 1.208 | [1.197, 1.218] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 8.00ms | 8.00ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d100/n22033 | call | 16.00ms | 15.01ms | 1.064 | [1.054, 1.075] | faster |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d100/n22033 | call | 5.44ms | 5.46ms | 1.001 | [0.973, 1.030] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d100/n22033 | call | 705.07us | 713.59us | 0.991 | [0.962, 1.022] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 39.70ms | 40.28ms | 0.990 | [0.977, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d100/n22033 | call | 69.20ms | 69.67ms | 0.996 | [0.984, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 79.47ms | 79.40ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/assign_grown/cc/b1/d10/n4892 | call | (not in A) | 462.44us | - | - | new case |
| micro/dim_adapt_ref/assign_grown/cc/b1/d50/n17794 | call | (not in A) | 5.85ms | - | - | new case |
| micro/dim_adapt_ref/assign_grown/cc/b1/d100/n22033 | call | (not in A) | 8.26ms | - | - | new case |

Sum of medians (call, common cases): A = 806.91ms, B = 738.63ms, saved = 68.28ms (1.092x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.8%, 0.9%, 0.8%, 0.8%
Round durations (s): 19, 19, 19, 19, 19 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 95s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
