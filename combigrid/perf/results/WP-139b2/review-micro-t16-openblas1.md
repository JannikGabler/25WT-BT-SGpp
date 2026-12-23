A/B `micro`: A=`WP-139b2-before` B=`WP-139b2-after2`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/sg/cc/b0/d8/L2 | call | 12.33ms | 12.48ms | 0.987 | [0.977, 0.997] | SLOWER |
| micro/interp/sg/cc/b0/d5/L5 | call | 5.51ms | 5.56ms | 0.992 | [0.980, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 1.10ms | 1.12ms | 0.970 | [0.870, 1.082] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 1.29ms | 1.29ms | 1.005 | [0.979, 1.032] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 80.84us | 81.58us | 0.988 | [0.979, 0.997] | SLOWER |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 1.63ms | 1.64ms | 1.002 | [0.968, 1.038] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 7.75us | 7.61us | 1.011 | [0.953, 1.073] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 9.38us | 9.28us | 1.002 | [0.968, 1.038] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 16.26us | 16.12us | 1.004 | [0.972, 1.038] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 6.99us | 6.97us | 0.997 | [0.959, 1.036] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 6.43us | 6.40us | 0.996 | [0.960, 1.035] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L2 | call | 10.73us | 10.68us | 1.012 | [0.971, 1.056] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 7.07us | 7.03us | 1.015 | [0.981, 1.050] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 6.46us | 6.34us | 1.025 | [0.972, 1.081] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 10.66us | 10.66us | 0.996 | [0.954, 1.040] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L0 | call | 7.01us | 7.05us | 0.989 | [0.978, 1.000] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 6.34us | 6.46us | 0.978 | [0.946, 1.012] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L2 | call | 10.61us | 10.57us | 0.992 | [0.960, 1.026] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 7.00us | 6.98us | 1.006 | [0.991, 1.021] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L7 | call | 43.71us | 44.15us | 0.978 | [0.947, 1.011] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 193.64us | 193.74us | 0.987 | [0.924, 1.054] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 8.97us | 9.03us | 0.965 | [0.908, 1.026] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 8.46us | 8.37us | 1.013 | [0.995, 1.032] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L2 | call | 12.40us | 12.38us | 1.020 | [0.985, 1.055] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 31.61us | 31.84us | 0.991 | [0.982, 1.000] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 10.89us | 11.25us | 0.965 | [0.956, 0.975] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 10.59us | 10.92us | 0.997 | [0.946, 1.050] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 20.10us | 21.61us | 0.931 | [0.915, 0.947] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 35.17us | 33.32us | 1.043 | [1.008, 1.080] | faster |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 31.84us | 31.11us | 0.998 | [0.930, 1.071] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 40.31us | 37.06us | 1.069 | [1.013, 1.128] | faster |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 84.02us | 73.60us | 1.094 | [0.990, 1.209] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 69.90us | 68.16us | 1.064 | [0.934, 1.211] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 63.54us | 60.89us | 0.945 | [0.748, 1.195] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 938.71us | 942.77us | 0.968 | [0.916, 1.023] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 946.47us | 945.70us | 1.012 | [0.981, 1.045] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 944.01us | 944.70us | 0.990 | [0.962, 1.019] | ~ (noise) |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 9.10us | 9.86us | 0.939 | [0.901, 0.980] | SLOWER |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 9.29us | 9.85us | 0.967 | [0.925, 1.011] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 3.38ms | 3.38ms | 1.001 | [0.960, 1.044] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 1.07ms | 1.07ms | 0.999 | [0.993, 1.004] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 303.23us | 303.12us | 0.998 | [0.982, 1.014] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 770.26us | 782.61us | 0.987 | [0.955, 1.019] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 38.12us | 38.46us | 0.996 | [0.970, 1.022] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 896.67us | 855.83us | 1.050 | [1.026, 1.074] | faster |
| micro/gen/sg/cc/b0/d2/L20 | call | 46.63ms | 51.41ms | 0.976 | [0.790, 1.205] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 210.70us | 209.26us | 1.032 | [0.966, 1.102] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 3.77ms | 3.79ms | 1.004 | [0.985, 1.024] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 2.00ms | 1.93ms | 1.027 | [0.990, 1.066] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 146.93us | 149.01us | 0.968 | [0.934, 1.004] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L0 | call | 13.01us | 14.32us | 0.907 | [0.902, 0.911] | SLOWER |
| micro/gen/sg/cc/b1/d100/L1 | call | 51.94us | 52.85us | 0.978 | [0.960, 0.996] | SLOWER |
| micro/gen/sg/cc/b1/d100/L2 | call | 511.04us | 509.29us | 1.003 | [0.992, 1.015] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L2/shifted | call | 689.33us | 727.04us | 0.942 | [0.901, 0.984] | SLOWER |
| micro/gen/dsg/cc/b1/d100/L2 | call | 510.94us | 513.90us | 0.981 | [0.910, 1.058] | ~ (noise) |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 2.93ms | 4.11ms | 0.714 | [0.705, 0.722] | SLOWER |
| micro/gen/sg_concurrent/cc/b1/d5/L1 | call | 693.91us | 726.15us | 0.926 | [0.854, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 829.35us | 832.44us | 0.986 | [0.960, 1.013] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 4.70ms | 6.28ms | 0.837 | [0.494, 1.417] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 59.25ms | 59.54ms | 0.998 | [0.853, 1.168] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 990.5ns | 1.12us | 0.826 | [0.727, 0.939] | SLOWER |
| micro/node_storage/lookup_hit/d2L20 | call | 739.8ns | 766.8ns | 0.954 | [0.899, 1.011] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 11.98ms | 12.43ms | 0.993 | [0.910, 1.084] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 1.63ms | 1.65ms | 0.995 | [0.930, 1.065] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 48.28ms | 52.76ms | 0.919 | [0.793, 1.065] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 7.38ms | 5.88ms | 1.341 | [1.015, 1.771] | faster |

Sum of medians (call, common cases): A = 224.21ms, B = 235.74ms, saved = -11523153.0ns (0.951x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 29, 29, 30, 29, 30 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 147s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
