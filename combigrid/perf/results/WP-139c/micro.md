A/B `micro`: A=`WP-139c-before` B=`WP-139c-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/operator/equi/b0/d3/L12 | call | 24.22ms | 24.17ms | 1.001 | [0.992, 1.010] | ~ (noise) |
| micro/dsg/operator/equi/b0/d5/L8 | call | 47.66ms | 47.36ms | 1.006 | [1.002, 1.010] | faster |
| micro/dsg/operator/equi/b1/d15/L4 | call | 20.11ms | 20.19ms | 0.996 | [0.992, 1.000] | SLOWER |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.02ms | 7.01ms | 0.987 | [0.952, 1.023] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 62.25ms | 62.44ms | 1.005 | [0.988, 1.023] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 120.62us | 120.98us | 0.993 | [0.984, 1.002] | ~ (noise) |
| micro/dsg/prepare/equi/b1/d20/L6 | call | 32.03ms | 31.78ms | 1.011 | [0.992, 1.029] | ~ (noise) |
| micro/dsg/sub_tries/equi/b1/d20/L6/s256 | call | 19.82ms | 19.54ms | 1.017 | [1.010, 1.025] | faster |
| micro/dsg/sub_tries/equi/b0/d10/L7/s16 | call | 8.20ms | 8.21ms | 0.997 | [0.986, 1.008] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 3.90us | 3.90us | 1.000 | [0.987, 1.014] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 5.67us | 5.62us | 1.009 | [1.003, 1.014] | faster |
| micro/interp/dsg/equi/b0/d3/L2 | call | 21.52us | 21.49us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 133.19us | 133.71us | 0.996 | [0.992, 0.999] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 8.50us | 8.81us | 0.969 | [0.961, 0.977] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 8.48us | 8.67us | 0.979 | [0.974, 0.984] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 10.45us | 10.60us | 0.984 | [0.972, 0.996] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 10.35us | 10.53us | 0.984 | [0.975, 0.994] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 28.66us | 28.49us | 1.007 | [1.003, 1.011] | faster |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 28.24us | 28.29us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 914.53us | 911.18us | 1.004 | [1.000, 1.008] | faster |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 914.84us | 909.37us | 1.010 | [0.997, 1.023] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.91ms | 34.87ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.80ms | 10.81ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.07ms | 3.06ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.17ms | 5.17ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 257.06us | 258.24us | 0.992 | [0.978, 1.007] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 88.17ms | 88.06ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d8/L5 | call | 9.02ms | 9.04ms | 0.984 | [0.947, 1.024] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 703.70us | 705.47us | 0.998 | [0.994, 1.001] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.60us | 7.59us | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/gen/complete_closure/d20/L6 | call | 7.23ms | 7.33ms | 0.986 | [0.976, 0.995] | SLOWER |
| micro/gen/complete_closure/d6/L12 | call | 375.78us | 375.43us | 0.999 | [0.993, 1.006] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.65ms | 3.67ms | 0.997 | [0.988, 1.007] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 3.67ms | 3.67ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.12ms | 68.45ms | 0.980 | [0.937, 1.025] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 196.61us | 199.96us | 0.981 | [0.974, 0.987] | SLOWER |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.49ms | 16.48ms | 1.011 | [0.976, 1.047] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.86ms | 9.83ms | 1.003 | [0.989, 1.017] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 864.51us | 865.57us | 0.999 | [0.989, 1.010] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L0 | call | 14.29us | 16.06us | 0.892 | [0.859, 0.927] | SLOWER |
| micro/gen/sg/cc/b1/d100/L1 | call | 52.48us | 55.21us | 0.951 | [0.930, 0.974] | SLOWER |
| micro/gen/sg/cc/b1/d100/L2 | call | 1.50ms | 1.50ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L2/shifted | call | 1.66ms | 1.66ms | 0.994 | [0.988, 1.000] | ~ (noise) |
| micro/gen/dsg/cc/b1/d100/L2 | call | 1.50ms | 1.50ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 1.77ms | 1.85ms | 0.961 | [0.952, 0.970] | SLOWER |
| micro/gen/sg_concurrent/cc/b1/d5/L1 | call | 382.86us | 385.15us | 0.997 | [0.987, 1.008] | ~ (noise) |
| micro/gen/dsg_concurrent/cc/b1/d100/L1 | call | 1.88ms | 1.93ms | 0.974 | [0.963, 0.985] | SLOWER |
| micro/gen/dsg/cc/b1/d100/L0 | call | 14.50us | 15.74us | 0.913 | [0.888, 0.939] | SLOWER |
| micro/gen/dsg/cc/b1/d100/L1 | call | 55.86us | 57.40us | 0.970 | [0.954, 0.986] | SLOWER |
| micro/gen/dsg/equi/b0/d2/L20 | call | 1.37ms | 1.37ms | 0.998 | [0.968, 1.029] | ~ (noise) |
| micro/dsg/prepare/equi/b0/d2/L20 | call | 202.30ms | 132.60ms | 1.514 | [1.489, 1.539] | faster |
| micro/gen/dsg/cc/b0/d2/L20 | call | 34.55ms | 34.52ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dsg/prepare/cc/b0/d2/L20 | call | 421.78ms | 364.62ms | 1.157 | [1.146, 1.168] | faster |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.44ms | 1.44ms | 1.010 | [0.972, 1.049] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.83ms | 2.81ms | 1.004 | [0.983, 1.025] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 170.88ms | 168.70ms | 1.008 | [0.989, 1.027] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.65ms | 9.69ms | 0.994 | [0.982, 1.007] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 9.60ms | 9.72ms | 0.988 | [0.984, 0.991] | SLOWER |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 3.94ms | 4.02ms | 0.982 | [0.975, 0.988] | SLOWER |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.50ms | 10.50ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.39ms | 12.32ms | 0.999 | [0.972, 1.026] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 36.55ms | 36.92ms | 0.985 | [0.976, 0.994] | SLOWER |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 51.83ms | 51.75ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 1.10us | 1.08us | 1.018 | [1.013, 1.023] | faster |
| micro/node_storage/lookup_hit/d2L20 | call | 703.9ns | 703.1ns | 1.064 | [0.899, 1.259] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 281.31us | 282.65us | 0.995 | [0.992, 0.999] | SLOWER |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 26.78us | 26.80us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 68.24ms | 68.49ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.79ms | 2.80ms | 0.959 | [0.860, 1.070] | ~ (noise) |
| micro/dsg/index_build/refined/cc/b1/d10/n4892 | call | 376.11us | 364.87us | 1.025 | [1.006, 1.045] | faster |
| micro/dsg/index_build/refined/cc/b1/d50/n17794 | call | 5.39ms | 5.39ms | 0.997 | [0.987, 1.007] | ~ (noise) |
| micro/dsg/index_build/refined/cc/b1/d100/n22033 | call | 18.39ms | 18.50ms | 1.006 | [0.983, 1.031] | ~ (noise) |

Sum of medians (call, common cases): A = 1.560s, B = 1.432s, saved = 128.45ms (1.090x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.4%, 0.8%
Round durations (s): 42, 42, 42, 42, 42 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 209s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
