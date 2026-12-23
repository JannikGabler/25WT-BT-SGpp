A/B `micro`: A=`WP-139b2-before` B=`WP-139b2-after2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/sg/cc/b0/d8/L2 | call | 126.72ms | 126.52ms | 1.006 | [0.996, 1.017] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.08ms | 62.16ms | 0.997 | [0.988, 1.007] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.31ms | 12.31ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.87ms | 12.87ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 822.95us | 823.47us | 0.998 | [0.994, 1.003] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.13ms | 18.18ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.41us | 4.44us | 0.993 | [0.985, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.32us | 26.25us | 1.007 | [0.993, 1.021] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 112.44us | 112.44us | 0.997 | [0.985, 1.009] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 1.67us | 1.66us | 1.010 | [0.993, 1.028] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 3.35us | 3.35us | 0.997 | [0.983, 1.012] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L2 | call | 37.26us | 37.20us | 0.995 | [0.977, 1.013] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 1.63us | 1.65us | 0.989 | [0.975, 1.003] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 3.34us | 3.40us | 0.983 | [0.973, 0.993] | SLOWER |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 37.14us | 37.21us | 0.998 | [0.993, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L0 | call | 1.66us | 1.66us | 1.015 | [0.989, 1.042] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.34us | 3.36us | 0.991 | [0.983, 1.000] | SLOWER |
| micro/interp/sg/cc/b0/d3/L2 | call | 37.18us | 37.13us | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 12.48us | 12.44us | 1.003 | [0.996, 1.009] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L7 | call | 272.85us | 273.21us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 2.08ms | 2.08ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 3.88us | 3.89us | 0.996 | [0.984, 1.009] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 5.61us | 5.72us | 0.982 | [0.970, 0.993] | SLOWER |
| micro/interp/dsg/equi/b0/d3/L2 | call | 21.51us | 21.54us | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 133.47us | 133.34us | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 3.17us | 3.55us | 0.894 | [0.884, 0.905] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 3.10us | 3.52us | 0.893 | [0.876, 0.910] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 8.13us | 8.63us | 0.944 | [0.934, 0.954] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 5.19us | 5.61us | 0.924 | [0.915, 0.933] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 5.12us | 5.60us | 0.912 | [0.892, 0.932] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 9.90us | 10.50us | 0.943 | [0.929, 0.956] | SLOWER |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 40.08us | 40.34us | 0.995 | [0.980, 1.011] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 39.83us | 40.13us | 0.991 | [0.987, 0.995] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 27.90us | 28.39us | 0.983 | [0.979, 0.986] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 1.04ms | 1.04ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 1.04ms | 1.04ms | 0.999 | [0.992, 1.007] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 914.79us | 916.82us | 1.135 | [0.796, 1.617] | ~ (noise) |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 4.38us | 4.73us | 0.926 | [0.918, 0.933] | SLOWER |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 4.25us | 4.60us | 0.924 | [0.911, 0.938] | SLOWER |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.85ms | 34.88ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.81ms | 10.82ms | 1.006 | [0.991, 1.021] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.06ms | 3.06ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.16ms | 5.17ms | 1.002 | [0.990, 1.015] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 258.14us | 257.41us | 1.002 | [0.998, 1.007] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 3.65ms | 3.67ms | 0.996 | [0.992, 1.000] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.09ms | 68.32ms | 0.986 | [0.953, 1.020] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 198.13us | 196.14us | 1.009 | [1.005, 1.014] | faster |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.48ms | 16.49ms | 1.036 | [0.936, 1.148] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.79ms | 9.74ms | 1.003 | [1.000, 1.007] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 872.86us | 869.89us | 1.003 | [0.995, 1.011] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L0 | call | 12.89us | 14.25us | 0.904 | [0.897, 0.911] | SLOWER |
| micro/gen/sg/cc/b1/d100/L1 | call | 51.79us | 52.84us | 0.988 | [0.957, 1.021] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L2 | call | 1.50ms | 1.49ms | 1.004 | [1.000, 1.008] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L2/shifted | call | 1.63ms | 1.65ms | 0.976 | [0.952, 1.001] | ~ (noise) |
| micro/gen/dsg/cc/b1/d100/L2 | call | 1.50ms | 1.50ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 1.75ms | 1.78ms | 0.983 | [0.977, 0.988] | SLOWER |
| micro/gen/sg_concurrent/cc/b1/d5/L1 | call | 381.20us | 386.53us | 0.990 | [0.981, 0.999] | SLOWER |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.43ms | 1.43ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.81ms | 2.82ms | 0.997 | [0.988, 1.006] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 167.89ms | 168.42ms | 0.996 | [0.986, 1.006] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 1.01us | 1.10us | 0.891 | [0.786, 1.011] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 687.5ns | 707.3ns | 0.959 | [0.922, 0.997] | SLOWER |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 247.14us | 282.83us | 0.863 | [0.778, 0.958] | SLOWER |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 26.42us | 26.79us | 0.985 | [0.981, 0.989] | SLOWER |
| micro/node_storage/cold/cc/d2L20 | call | 68.16ms | 68.12ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.80ms | 2.80ms | 1.000 | [0.994, 1.007] | ~ (noise) |

Sum of medians (call, common cases): A = 642.29ms, B = 643.06ms, saved = -771974.7ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 32, 32, 32, 32, 32 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 160s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
