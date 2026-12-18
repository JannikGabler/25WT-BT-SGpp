A/B `micro`: A=`WP-109-before` B=`WP-109-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/prepare/equi/b1/d20/L6 | call | 95.16ms | 31.84ms | 2.969 | [2.900, 3.039] | faster |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.49ms | 10.60ms | 0.996 | [0.973, 1.019] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.33ms | 12.43ms | 0.995 | [0.977, 1.013] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.49ms | 30.38ms | 0.995 | [0.973, 1.018] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 54.25ms | 53.53ms | 1.009 | [1.003, 1.015] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.01ms | 8.02ms | 1.002 | [0.970, 1.036] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.18ms | 15.20ms | 0.996 | [0.979, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.26ms | 7.28ms | 0.993 | [0.973, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 760.31us | 757.89us | 1.002 | [0.978, 1.028] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.36ms | 2.36ms | 0.995 | [0.986, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d10/n4892 | call | 7.96ms | 8.09ms | 0.985 | [0.959, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d10/n4892 | call | 15.52ms | 15.68ms | 0.991 | [0.967, 1.015] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d10/n4892 | call | 784.28us | 793.02us | 0.991 | [0.980, 1.002] | ~ (noise) |
| micro/dsg/index_build/refined/cc/b1/d10/n4892 | call | 1.37ms | 461.59us | 2.965 | [2.922, 3.009] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d10/n4892 | call | 1.20ms | 334.99us | 3.582 | [3.552, 3.612] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 29.24ms | 28.85ms | 1.013 | [1.001, 1.025] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 75.57ms | 75.39ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 33.19ms | 32.76ms | 1.013 | [0.999, 1.027] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.89ms | 4.83ms | 1.014 | [1.010, 1.018] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.07ms | 30.09ms | 1.009 | [0.983, 1.036] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d50/n17794 | call | 38.84ms | 36.29ms | 1.072 | [1.063, 1.081] | faster |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d50/n17794 | call | 76.31ms | 66.40ms | 1.150 | [1.142, 1.158] | faster |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d50/n17794 | call | 4.91ms | 4.84ms | 1.016 | [1.012, 1.020] | faster |
| micro/dsg/index_build/refined/cc/b1/d50/n17794 | call | 31.06ms | 5.55ms | 5.594 | [5.571, 5.617] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d50/n17794 | call | 31.03ms | 5.36ms | 5.772 | [5.697, 5.848] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.53ms | 77.20ms | 1.018 | [1.013, 1.023] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.31ms | 119.46ms | 1.018 | [1.012, 1.023] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 65.88ms | 64.60ms | 1.018 | [1.013, 1.023] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.96ms | 7.72ms | 1.031 | [1.028, 1.035] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 79.28ms | 78.92ms | 1.006 | [1.000, 1.011] | faster |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d100/n22033 | call | 70.36ms | 77.59ms | 0.902 | [0.898, 0.907] | SLOWER |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d100/n22033 | call | 123.42ms | 120.87ms | 1.020 | [1.009, 1.031] | faster |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d100/n22033 | call | 8.00ms | 7.78ms | 1.028 | [1.024, 1.032] | faster |
| micro/dsg/index_build/refined/cc/b1/d100/n22033 | call | 96.78ms | 18.80ms | 5.129 | [4.989, 5.272] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d100/n22033 | call | 98.16ms | 18.39ms | 5.367 | [5.294, 5.441] | faster |

Sum of medians (call, common cases): A = 1.368s, B = 1.079s, saved = 288.51ms (1.267x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.4%, 0.3%, 0.1%, 0.1%
Round durations (s): 22, 22, 22, 22, 22 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 111s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
