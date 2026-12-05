A/B `micro`: A=`WP-104-before` B=`WP-104-after-v3`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.64ms | 45.15ms | 1.010 | [1.000, 1.019] | faster |
| micro/gen/complete_mis_with_coeffs/d6/L12 | call | 1.02ms | 1.01ms | 1.011 | [0.999, 1.024] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.26ms | 11.18ms | 1.007 | [0.996, 1.018] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.25ms | 11.30ms | 0.997 | [0.984, 1.011] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.26ms | 68.28ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 103.09us | 102.25us | 1.010 | [0.996, 1.025] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.84ms | 15.83ms | 1.001 | [0.992, 1.011] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.23ms | 9.28ms | 0.994 | [0.984, 1.003] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 120.99us | 121.37us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.32ms | 2.32ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.80ms | 2.79ms | 1.005 | [0.989, 1.020] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 168.62ms | 168.04ms | 1.002 | [0.999, 1.006] | ~ (noise) |

Sum of medians (call, common cases): A = 336.47ms, B = 335.42ms, saved = 1.05ms (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.3%, 0.3%, 0.3%
Round durations (s): 8, 8, 8, 8, 8 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 38s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
