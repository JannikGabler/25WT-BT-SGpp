A/B `micro`: A=`WP-109-before` B=`WP-109-v3` (then named WP-109-after), 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/prepare/equi/b1/d20/L6 | call | 95.28ms | 31.86ms | 2.985 | [2.954, 3.017] | faster |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.45ms | 10.44ms | 1.002 | [0.980, 1.024] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.35ms | 12.41ms | 0.999 | [0.986, 1.013] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.55ms | 30.44ms | 1.005 | [0.995, 1.016] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 54.40ms | 54.09ms | 1.009 | [1.001, 1.016] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.85ms | 7.97ms | 0.995 | [0.985, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.17ms | 14.88ms | 1.008 | [0.984, 1.033] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.10ms | 7.26ms | 0.986 | [0.958, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 766.21us | 760.19us | 1.004 | [0.994, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.36ms | 2.35ms | 1.006 | [0.996, 1.016] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d10/n4892 | call | 7.82ms | 8.09ms | 0.969 | [0.951, 0.987] | SLOWER |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d10/n4892 | call | 15.53ms | 15.65ms | 1.005 | [0.955, 1.058] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d10/n4892 | call | 786.64us | 793.02us | 0.994 | [0.979, 1.010] | ~ (noise) |
| micro/dsg/index_build/refined/cc/b1/d10/n4892 | call | 1.37ms | 467.98us | 2.934 | [2.910, 2.959] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d10/n4892 | call | 1.20ms | 340.13us | 3.540 | [3.523, 3.557] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 29.09ms | 28.95ms | 1.007 | [0.995, 1.018] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 75.97ms | 75.68ms | 1.003 | [0.995, 1.011] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 33.22ms | 32.64ms | 1.018 | [1.011, 1.025] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.89ms | 4.84ms | 1.009 | [1.003, 1.015] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.50ms | 30.22ms | 1.007 | [0.997, 1.017] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d50/n17794 | call | 38.69ms | 36.12ms | 1.072 | [1.063, 1.081] | faster |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d50/n17794 | call | 76.14ms | 66.29ms | 1.145 | [1.135, 1.156] | faster |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d50/n17794 | call | 4.93ms | 4.86ms | 1.014 | [1.010, 1.018] | faster |
| micro/dsg/index_build/refined/cc/b1/d50/n17794 | call | 31.02ms | 5.55ms | 5.571 | [5.509, 5.633] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d50/n17794 | call | 30.79ms | 5.35ms | 5.732 | [5.658, 5.807] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.65ms | 77.49ms | 1.017 | [1.009, 1.024] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.52ms | 119.61ms | 1.019 | [1.008, 1.030] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 66.08ms | 64.63ms | 1.024 | [1.015, 1.034] | faster |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.94ms | 7.71ms | 1.031 | [1.025, 1.037] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 79.38ms | 78.49ms | 1.008 | [1.000, 1.017] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d100/n22033 | call | 69.51ms | 77.19ms | 0.903 | [0.898, 0.908] | SLOWER |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d100/n22033 | call | 122.78ms | 121.60ms | 1.014 | [1.007, 1.021] | faster |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d100/n22033 | call | 7.98ms | 7.78ms | 1.024 | [1.017, 1.032] | faster |
| micro/dsg/index_build/refined/cc/b1/d100/n22033 | call | 97.00ms | 18.48ms | 5.313 | [5.148, 5.482] | faster |
| micro/dsg/coeff_trie/refined/cc/b1/d100/n22033 | call | 98.47ms | 18.27ms | 5.375 | [5.302, 5.449] | faster |

Sum of medians (call, common cases): A = 1.368s, B = 1.080s, saved = 287.97ms (1.267x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.2%, 0.2%, 0.2%
Round durations (s): 22, 22, 22, 22, 22 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 111s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
