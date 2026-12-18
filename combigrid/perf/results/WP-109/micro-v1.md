A/B `micro`: A=`WP-109-before` B=`WP-109-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/prepare/equi/b1/d20/L6 | call | 94.80ms | 56.69ms | 1.668 | [1.653, 1.683] | faster |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.47ms | 10.37ms | 1.003 | [0.983, 1.023] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.37ms | 12.40ms | 0.989 | [0.964, 1.014] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.76ms | 30.34ms | 1.012 | [1.003, 1.021] | faster |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 54.57ms | 54.33ms | 1.008 | [1.001, 1.015] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.87ms | 7.84ms | 1.007 | [0.984, 1.030] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.91ms | 14.99ms | 0.999 | [0.993, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.16ms | 7.29ms | 0.967 | [0.873, 1.071] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 758.33us | 758.67us | 0.999 | [0.988, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.35ms | 2.35ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d10/n4892 | call | 7.90ms | 8.00ms | 0.983 | [0.951, 1.016] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d10/n4892 | call | 15.44ms | 15.51ms | 0.996 | [0.980, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d10/n4892 | call | 788.35us | 783.52us | 1.006 | [0.982, 1.031] | ~ (noise) |
| micro/dsg/index_build/refined/cc/b1/d10/n4892 | call | 1.38ms | 1.32ms | 1.043 | [1.033, 1.053] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d10/n4892 | call | 1.20ms | 1.09ms | 1.101 | [1.088, 1.115] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 29.17ms | 28.79ms | 1.008 | [0.991, 1.025] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 75.91ms | 75.62ms | 1.007 | [1.001, 1.013] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 33.38ms | 32.77ms | 1.015 | [1.009, 1.020] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.88ms | 4.83ms | 1.010 | [1.007, 1.014] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 29.97ms | 30.07ms | 0.996 | [0.989, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d50/n17794 | call | 38.90ms | 36.15ms | 1.086 | [1.062, 1.112] | faster |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d50/n17794 | call | 76.17ms | 66.29ms | 1.151 | [1.133, 1.168] | faster |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d50/n17794 | call | 4.91ms | 4.85ms | 1.013 | [1.009, 1.017] | faster |
| micro/dsg/index_build/refined/cc/b1/d50/n17794 | call | 30.91ms | 11.67ms | 2.656 | [2.610, 2.703] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d50/n17794 | call | 30.82ms | 11.38ms | 2.698 | [2.660, 2.736] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.92ms | 77.13ms | 1.021 | [1.007, 1.035] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.36ms | 119.72ms | 1.015 | [1.010, 1.020] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 65.72ms | 64.58ms | 1.018 | [1.010, 1.025] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.94ms | 7.73ms | 1.029 | [1.024, 1.034] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 78.85ms | 79.11ms | 0.997 | [0.987, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d100/n22033 | call | 69.96ms | 77.64ms | 0.904 | [0.892, 0.917] | SLOWER |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d100/n22033 | call | 122.45ms | 120.53ms | 1.014 | [1.010, 1.017] | faster |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d100/n22033 | call | 7.98ms | 7.77ms | 1.024 | [1.018, 1.030] | faster |
| micro/dsg/index_build/refined/cc/b1/d100/n22033 | call | 96.64ms | 91.74ms | 1.055 | [1.049, 1.060] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d100/n22033 | call | 98.21ms | 92.40ms | 1.062 | [1.055, 1.068] | faster |

Sum of medians (call, common cases): A = 1.366s, B = 1.265s, saved = 100.96ms (1.080x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.3%, 0.2%, 0.2%, 0.2%
Round durations (s): 22, 22, 22, 22, 23 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 112s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
