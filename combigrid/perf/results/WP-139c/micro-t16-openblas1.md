A/B `micro`: A=`WP-139c-before` B=`WP-139c-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/operator/equi/b0/d3/L12 | call | 2.66ms | 2.67ms | 1.005 | [0.983, 1.027] | ~ (noise) |
| micro/dsg/operator/equi/b0/d5/L8 | call | 5.24ms | 5.24ms | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/dsg/operator/equi/b1/d15/L4 | call | 2.17ms | 2.17ms | 0.980 | [0.913, 1.051] | ~ (noise) |
| micro/dsg/prepare/equi/b1/d20/L6 | call | 31.76ms | 31.53ms | 1.007 | [0.992, 1.022] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 9.16us | 8.98us | 1.029 | [0.977, 1.083] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 8.57us | 8.53us | 1.012 | [0.982, 1.043] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L2 | call | 12.34us | 12.28us | 0.984 | [0.937, 1.034] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 31.98us | 31.83us | 0.999 | [0.963, 1.037] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 20.93us | 21.69us | 0.956 | [0.890, 1.026] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 39.34us | 37.90us | 1.027 | [0.978, 1.078] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 64.33us | 64.64us | 1.014 | [0.937, 1.098] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 943.44us | 953.66us | 0.970 | [0.912, 1.033] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 3.39ms | 3.39ms | 1.009 | [0.983, 1.035] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 1.07ms | 1.07ms | 1.014 | [0.985, 1.044] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 303.01us | 302.94us | 0.993 | [0.966, 1.020] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 765.86us | 762.34us | 0.999 | [0.985, 1.012] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 38.74us | 38.45us | 1.001 | [0.985, 1.018] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 8.71ms | 8.72ms | 0.996 | [0.982, 1.009] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d8/L5 | call | 962.49us | 962.31us | 1.005 | [0.984, 1.026] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 111.44us | 111.76us | 1.010 | [0.993, 1.026] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.69us | 7.62us | 1.011 | [0.992, 1.029] | ~ (noise) |
| micro/gen/complete_closure/d20/L6 | call | 2.40ms | 2.41ms | 1.002 | [0.979, 1.026] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 99.32us | 99.85us | 0.991 | [0.939, 1.045] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 907.93us | 916.68us | 0.996 | [0.910, 1.089] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 47.47ms | 50.67ms | 0.972 | [0.738, 1.279] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 210.34us | 218.96us | 0.951 | [0.922, 0.982] | SLOWER |
| micro/gen/dsg/equi/b1/d20/L6 | call | 3.81ms | 3.80ms | 1.013 | [0.963, 1.065] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 1.93ms | 2.00ms | 0.960 | [0.946, 0.974] | SLOWER |
| micro/gen/dsg/equi/b0/d3/L16 | call | 149.85us | 149.72us | 1.012 | [0.982, 1.043] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L0 | call | 14.39us | 15.85us | 0.899 | [0.873, 0.926] | SLOWER |
| micro/gen/sg/cc/b1/d100/L1 | call | 53.23us | 55.37us | 0.987 | [0.895, 1.089] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L2 | call | 515.49us | 505.87us | 0.977 | [0.910, 1.049] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L2/shifted | call | 737.30us | 729.79us | 1.008 | [1.000, 1.016] | faster |
| micro/gen/dsg/cc/b1/d100/L2 | call | 518.59us | 511.94us | 1.042 | [0.974, 1.115] | ~ (noise) |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 4.17ms | 6.14ms | 0.683 | [0.665, 0.702] | SLOWER |
| micro/gen/sg_concurrent/cc/b1/d5/L1 | call | 725.03us | 749.76us | 0.961 | [0.941, 0.981] | SLOWER |
| micro/gen/dsg_concurrent/cc/b1/d100/L1 | call | 4.43ms | 6.26ms | 0.710 | [0.687, 0.733] | SLOWER |
| micro/gen/dsg/cc/b1/d100/L0 | call | 14.64us | 15.78us | 0.921 | [0.895, 0.947] | SLOWER |
| micro/gen/dsg/cc/b1/d100/L1 | call | 56.36us | 58.32us | 0.970 | [0.952, 0.988] | SLOWER |
| micro/gen/dsg/equi/b0/d2/L20 | call | 1.44ms | 1.69ms | 0.766 | [0.489, 1.201] | ~ (noise) |
| micro/dsg/prepare/equi/b0/d2/L20 | call | 201.20ms | 131.27ms | 1.529 | [1.523, 1.534] | faster |
| micro/gen/dsg/cc/b0/d2/L20 | call | 23.49ms | 24.09ms | 0.985 | [0.906, 1.071] | ~ (noise) |
| micro/dsg/prepare/cc/b0/d2/L20 | call | 415.31ms | 363.15ms | 1.143 | [1.139, 1.147] | faster |
| micro/gen/sg/equi/b1/d10/L7 | call | 827.43us | 841.52us | 0.988 | [0.978, 0.999] | SLOWER |
| micro/gen/sg/equi/b0/d2/L20 | call | 5.58ms | 7.47ms | 0.786 | [0.615, 1.004] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 59.46ms | 59.68ms | 1.022 | [0.908, 1.150] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 3.67ms | 3.67ms | 1.003 | [0.996, 1.009] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 3.66ms | 3.67ms | 0.989 | [0.955, 1.025] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 1.68ms | 1.68ms | 0.992 | [0.968, 1.016] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 1.10us | 1.08us | 1.012 | [0.998, 1.027] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 771.0ns | 768.6ns | 1.005 | [0.996, 1.014] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 12.54ms | 12.66ms | 0.981 | [0.920, 1.045] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 1.69ms | 1.65ms | 1.066 | [1.000, 1.136] | faster |
| micro/node_storage/cold/cc/d2L20 | call | 51.53ms | 51.40ms | 1.022 | [0.886, 1.179] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 4.80ms | 6.00ms | 0.918 | [0.387, 2.175] | ~ (noise) |
| micro/dsg/index_build/refined/cc/b1/d10/n4892 | call | 375.76us | 366.52us | 1.027 | [1.014, 1.041] | faster |
| micro/dsg/index_build/refined/cc/b1/d50/n17794 | call | 5.44ms | 5.38ms | 1.006 | [0.987, 1.026] | ~ (noise) |
| micro/dsg/index_build/refined/cc/b1/d100/n22033 | call | 18.12ms | 18.39ms | 0.984 | [0.972, 0.997] | SLOWER |

Sum of medians (call, common cases): A = 937.36ms, B = 826.45ms, saved = 110.91ms (1.134x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 32, 31, 31, 31, 31 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 156s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
