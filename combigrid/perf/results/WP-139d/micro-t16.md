A/B `micro`: A=`WP-139d-before` B=`WP-139d-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/operator/cc/b0/d2/L16 | call | 16.52ms | 16.19ms | 1.007 | [0.934, 1.086] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 11.85ms | 12.17ms | 0.973 | [0.949, 0.997] | SLOWER |
| micro/quad/operator/cc/b1/d10/L5 | call | 4.72ms | 4.69ms | 1.005 | [0.991, 1.019] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 10.76ms | 10.75ms | 1.002 | [0.998, 1.007] | ~ (noise) |
| micro/quad/operator/cc/b2/d2/L16 | call | 10.76ms | 10.96ms | 0.977 | [0.968, 0.986] | SLOWER |
| micro/quad/operator/cc/b3/d5/L6 | call | 190.59us | 186.06us | 1.021 | [0.983, 1.061] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 184.77us | 181.41us | 0.990 | [0.908, 1.080] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 47.20ms | 48.99ms | 0.991 | [0.907, 1.083] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 429.46us | 433.07us | 0.995 | [0.973, 1.018] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 387.00us | 393.96us | 0.976 | [0.958, 0.994] | SLOWER |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 528.46us | 533.44us | 1.006 | [0.895, 1.131] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 524.75us | 527.82us | 1.000 | [0.968, 1.033] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 12.57ms | 12.36ms | 1.017 | [1.011, 1.024] | faster |
| micro/interp/sg/cc/b0/d5/L5 | call | 5.52ms | 5.51ms | 1.001 | [0.994, 1.009] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 1.29ms | 1.31ms | 0.984 | [0.958, 1.010] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 9.13us | 9.21us | 1.005 | [0.952, 1.061] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 5.89us | 5.37us | 1.104 | [1.091, 1.116] | faster |
| micro/interp/sg/equi/b0/d2/L1 | call | 5.30us | 5.06us | 1.068 | [1.020, 1.118] | faster |
| micro/interp/sg/equi/b0/d3/L2 | call | 10.40us | 10.45us | 0.985 | [0.964, 1.006] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 5.62us | 5.39us | 1.031 | [0.999, 1.064] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 5.24us | 5.03us | 1.024 | [0.989, 1.059] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 10.47us | 10.46us | 1.001 | [0.968, 1.035] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 5.27us | 4.96us | 1.069 | [1.016, 1.125] | faster |
| micro/interp/sg/equi/b0/d2/L7 | call | 43.37us | 44.06us | 0.988 | [0.953, 1.024] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 8.99us | 8.81us | 1.012 | [0.992, 1.032] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 8.47us | 7.62us | 1.117 | [1.101, 1.133] | faster |
| micro/interp/dsg/equi/b0/d3/L2 | call | 12.22us | 11.27us | 1.104 | [1.070, 1.140] | faster |
| micro/interp/dsg/equi/b0/d2/L7 | call | 31.77us | 30.64us | 1.049 | [1.008, 1.092] | faster |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 10.80us | 9.82us | 1.087 | [1.016, 1.163] | faster |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 21.20us | 20.57us | 1.038 | [1.006, 1.072] | faster |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 32.83us | 31.98us | 1.023 | [0.987, 1.061] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 37.04us | 38.85us | 0.940 | [0.900, 0.981] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 73.11us | 69.49us | 1.029 | [0.964, 1.098] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 64.74us | 63.27us | 1.047 | [0.989, 1.109] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 947.14us | 940.00us | 1.009 | [0.979, 1.041] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 937.83us | 954.94us | 0.992 | [0.964, 1.022] | ~ (noise) |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 9.37us | 9.11us | 1.025 | [1.010, 1.039] | faster |
| micro/interp/dsg/cc/b0/d8/L2 | call | 3.37ms | 3.33ms | 1.023 | [0.992, 1.056] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 1.07ms | 1.06ms | 1.007 | [1.002, 1.011] | faster |
| micro/interp/dsg/cc/b0/d2/L12 | call | 766.82us | 759.92us | 0.998 | [0.983, 1.013] | ~ (noise) |
| micro/interplin/sg/equi/b1/d10/L5 | call | 57.58ms | 57.65ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interplin/sg/equi/b1/d8/L5 | call | 4.73ms | 4.69ms | 1.006 | [0.994, 1.018] | ~ (noise) |
| micro/interplin/sg/equi/b1/d5/L8 | call | 362.47us | 362.14us | 1.021 | [0.987, 1.055] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 5.60us | 5.44us | 1.047 | [1.021, 1.074] | faster |
| micro/interplin/sg/equi/b1/d1/L10 | call | 4.05us | 3.97us | 0.997 | [0.968, 1.027] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.85us | 4.79us | 1.013 | [0.999, 1.026] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L6 | call | 8.16us | 7.97us | 1.008 | [0.968, 1.048] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L10 | call | 14.36us | 14.22us | 1.013 | [1.001, 1.025] | faster |
| micro/interplin/sg/equi/b1/d4/L6 | call | 29.32us | 29.14us | 1.019 | [0.986, 1.054] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 8.74ms | 8.70ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d8/L5 | call | 962.03us | 960.06us | 1.001 | [0.984, 1.019] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 110.56us | 110.56us | 0.995 | [0.953, 1.039] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.64us | 7.59us | 1.010 | [0.985, 1.035] | ~ (noise) |

Sum of medians (call, common cases): A = 203.50ms, B = 205.19ms, saved = -1692173.3ns (0.992x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 23, 23, 23, 23, 23 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 115s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
