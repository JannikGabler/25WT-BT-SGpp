A/B `micro`: A=`WP-92-before` B=`WP-92-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 126.39ms | 180.94ms | 0.790 | [0.606, 1.030] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 91.91ms | 86.63ms | 1.043 | [0.915, 1.190] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 88.77ms | 86.83ms | 1.009 | [0.915, 1.112] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.53ms | 30.68ms | 0.998 | [0.983, 1.013] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 911.25us | 910.01us | 1.220 | [0.707, 2.107] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.35us | 243.24us | 1.000 | [0.979, 1.022] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.25ms | 39.21ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 921.72us | 922.35us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.51us | 69.73us | 0.994 | [0.984, 1.004] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 8.90us | 8.85us | 1.008 | [0.985, 1.031] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.99us | 4.88us | 1.026 | [1.014, 1.038] | faster |
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.04ms | 45.09ms | 0.994 | [0.987, 1.002] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.86ms | 11.20ms | 1.043 | [1.011, 1.077] | faster |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.86ms | 11.20ms | 1.062 | [1.051, 1.074] | faster |
| micro/gen/sg/cc/b0/d2/L20 | call | 138.02ms | 98.63ms | 1.393 | [1.374, 1.412] | faster |
| micro/gen/sg/equi/b0/d5/L10 | call | 117.77us | 102.66us | 1.147 | [1.142, 1.151] | faster |
| micro/gen/dsg/equi/b1/d20/L6 | call | 18.73ms | 15.92ms | 1.177 | [1.166, 1.188] | faster |
| micro/gen/dsg/equi/b1/d15/L7 | call | 10.91ms | 9.29ms | 1.166 | [1.135, 1.198] | faster |
| micro/gen/dsg/equi/b0/d3/L16 | call | 1.85ms | 830.96us | 2.208 | [2.169, 2.247] | faster |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.42ms | 2.28ms | 1.063 | [1.059, 1.067] | faster |
| micro/gen/sg/equi/b0/d2/L20 | call | 70.63ms | 31.31ms | 2.260 | [2.239, 2.281] | faster |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 175.02ms | 167.85ms | 1.042 | [1.036, 1.049] | faster |
| micro/node_storage/lookup_hit/d20L6 | call | 3.50us | 3.51us | 1.000 | [0.979, 1.021] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 2.05us | 2.03us | 1.012 | [0.982, 1.042] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 68.34ms | 68.23ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.84ms | 2.86ms | 0.990 | [0.957, 1.025] | ~ (noise) |

Sum of medians (call, common cases): A = 936.64ms, B = 891.23ms, saved = 45.42ms (1.051x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 1.3%, 0.8%, 0.2%
Round durations (s): 17, 17, 17, 17, 17 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 85s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
