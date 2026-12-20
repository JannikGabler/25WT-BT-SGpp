A/B `micro`: A=`WP-07-before` B=`WP-07-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/sg/equi/b0/d3/L5 | call | 117.19us | 81.71us | 1.429 | [1.393, 1.466] | faster |
| micro/interp/sg/cc/b0/d1/L6 | call | 7.11us | 7.40us | 0.963 | [0.921, 1.007] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 8.96us | 9.27us | 0.921 | [0.801, 1.059] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 15.82us | 16.24us | 0.960 | [0.918, 1.004] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 4.34us | 4.78us | 0.924 | [0.900, 0.949] | SLOWER |
| micro/interp/sg/equi/b0/d2/L1 | call | 5.50us | 5.34us | 1.024 | [0.944, 1.110] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L2 | call | 12.30us | 11.38us | 1.076 | [1.058, 1.095] | faster |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 4.34us | 4.83us | 0.895 | [0.874, 0.917] | SLOWER |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 5.53us | 5.33us | 1.027 | [0.989, 1.067] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 12.39us | 11.36us | 1.085 | [1.065, 1.105] | faster |
| micro/interp/sg/cc/b0/d1/L0 | call | 4.34us | 7.20us | 0.595 | [0.581, 0.609] | SLOWER |
| micro/interp/sg/cc/b0/d2/L1 | call | 4.63us | 4.85us | 0.949 | [0.904, 0.996] | SLOWER |
| micro/interp/sg/cc/b0/d3/L2 | call | 10.14us | 10.60us | 0.952 | [0.936, 0.968] | SLOWER |
| micro/interp/sg/equi/b0/d2/L3 | call | 11.35us | 7.80us | 1.441 | [1.391, 1.492] | faster |
| micro/interp/sg/equi/b0/d2/L7 | call | 998.01us | 45.45us | 22.240 | [21.569, 22.933] | faster |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 349.81us | 194.42us | 1.758 | [1.652, 1.872] | faster |
| micro/interp/dsg/equi/b0/d1/L0 | call | 9.55us | 9.61us | 0.990 | [0.960, 1.022] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 8.71us | 8.34us | 1.050 | [1.034, 1.067] | faster |
| micro/interp/dsg/equi/b0/d3/L2 | call | 13.00us | 11.99us | 1.095 | [1.067, 1.123] | faster |
| micro/interp/dsg/equi/b0/d2/L7 | call | 982.21us | 32.14us | 29.678 | [28.110, 31.334] | faster |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 4.40us | 5.71us | 0.754 | [0.701, 0.811] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 17.52us | 19.84us | 0.887 | [0.877, 0.896] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 5.64us | 7.20us | 0.784 | [0.763, 0.804] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 12.90us | 14.95us | 0.871 | [0.835, 0.908] | SLOWER |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 12.59us | 15.08us | 0.832 | [0.792, 0.875] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 19.67us | 22.89us | 0.849 | [0.794, 0.907] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 1.00ms | 226.34us | 4.407 | [4.172, 4.655] | faster |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 999.10us | 231.32us | 4.303 | [4.185, 4.423] | faster |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 5.64us | 7.36us | 0.768 | [0.728, 0.809] | SLOWER |
| micro/interp/dsg/equi/b0/d3/L5 | call | 101.72us | 38.29us | 2.658 | [2.644, 2.671] | faster |

Sum of medians (call, common cases): A = 4.77ms, B = 1.08ms, saved = 3.69ms (4.416x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.1%, 0.2%
Round durations (s): 13, 13, 13, 13, 13 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 64s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
