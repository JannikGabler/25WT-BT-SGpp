A/B `micro`: A=`WP-109-before` B=`WP-109-v2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/prepare/equi/b1/d20/L6 | call | 95.54ms | 31.93ms | 2.993 | [2.967, 3.019] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.08ms | 7.78ms | 1.032 | [1.014, 1.049] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.97ms | 15.15ms | 0.993 | [0.973, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.28ms | 7.22ms | 1.012 | [0.977, 1.047] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 760.13us | 760.24us | 1.006 | [0.996, 1.016] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d10/n4892 | call | 7.99ms | 7.90ms | 1.009 | [0.980, 1.038] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d10/n4892 | call | 15.55ms | 15.36ms | 1.013 | [0.994, 1.032] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d10/n4892 | call | 792.41us | 790.88us | 1.001 | [0.983, 1.019] | ~ (noise) |
| micro/dsg/index_build/refined/cc/b1/d10/n4892 | call | 1.37ms | 464.48us | 2.947 | [2.923, 2.972] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d10/n4892 | call | 1.20ms | 339.28us | 3.543 | [3.486, 3.602] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 29.13ms | 38.24ms | 0.765 | [0.752, 0.778] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 75.75ms | 75.25ms | 1.009 | [1.003, 1.015] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 33.13ms | 32.78ms | 1.011 | [1.000, 1.023] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.89ms | 4.82ms | 1.012 | [1.004, 1.020] | faster |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d50/n17794 | call | 38.79ms | 38.39ms | 1.010 | [1.005, 1.015] | faster |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d50/n17794 | call | 76.14ms | 75.87ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d50/n17794 | call | 4.92ms | 4.83ms | 1.016 | [1.009, 1.023] | faster |
| micro/dsg/index_build/refined/cc/b1/d50/n17794 | call | 30.98ms | 5.53ms | 5.596 | [5.529, 5.663] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d50/n17794 | call | 30.78ms | 5.32ms | 5.778 | [5.675, 5.883] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.74ms | 77.28ms | 1.016 | [1.010, 1.023] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.36ms | 141.01ms | 0.860 | [0.853, 0.867] | SLOWER |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 66.16ms | 64.76ms | 1.020 | [1.010, 1.030] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.92ms | 7.73ms | 1.025 | [1.020, 1.031] | faster |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d100/n22033 | call | 70.30ms | 69.59ms | 1.018 | [1.004, 1.032] | faster |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d100/n22033 | call | 122.74ms | 121.15ms | 1.034 | [0.973, 1.099] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d100/n22033 | call | 7.97ms | 7.76ms | 1.029 | [1.022, 1.036] | faster |
| micro/dsg/index_build/refined/cc/b1/d100/n22033 | call | 96.99ms | 18.66ms | 5.201 | [5.088, 5.317] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d100/n22033 | call | 98.38ms | 18.40ms | 5.346 | [5.248, 5.447] | faster |

Sum of medians (call, common cases): A = 1.149s, B = 895.09ms, saved = 253.52ms (1.283x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.3%
Round durations (s): 17, 17, 17, 17, 17 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 87s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
