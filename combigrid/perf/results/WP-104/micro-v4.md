A/B `micro`: A=`WP-104-before` B=`WP-104-after-v4`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.29ms | 44.98ms | 1.007 | [0.998, 1.016] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d6/L12 | call | 1.02ms | 1.01ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.25ms | 11.20ms | 1.004 | [0.994, 1.013] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.26ms | 11.23ms | 0.994 | [0.975, 1.014] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.23ms | 68.16ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 103.06us | 102.38us | 1.007 | [0.999, 1.015] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.87ms | 15.79ms | 1.005 | [0.999, 1.011] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.25ms | 9.31ms | 0.996 | [0.990, 1.001] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 121.03us | 121.12us | 0.999 | [0.993, 1.006] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.30ms | 2.32ms | 0.996 | [0.990, 1.002] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.79ms | 2.79ms | 1.006 | [0.990, 1.022] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 168.49ms | 168.08ms | 1.001 | [0.994, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 335.97ms, B = 335.09ms, saved = 878.33us (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 1.0%, 0.4%, 0.3%, 0.4%, 0.4%
Round durations (s): 8, 8, 8, 8, 8 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 38s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
