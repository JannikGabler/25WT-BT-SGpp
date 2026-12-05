A/B `micro`: A=`WP-104-before` B=`WP-104-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.01ms | 45.03ms | 0.997 | [0.990, 1.003] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d6/L12 | call | 1.01ms | 1.01ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.17ms | 11.23ms | 0.998 | [0.988, 1.008] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.24ms | 11.18ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.32ms | 68.22ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 102.77us | 103.23us | 0.998 | [0.990, 1.005] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.87ms | 15.92ms | 0.990 | [0.970, 1.011] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.18ms | 9.20ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 120.86us | 121.42us | 0.997 | [0.990, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.31ms | 2.31ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.80ms | 2.79ms | 1.006 | [0.990, 1.022] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 167.44ms | 167.90ms | 0.998 | [0.994, 1.001] | ~ (noise) |

Sum of medians (call, common cases): A = 334.56ms, B = 335.00ms, saved = -431125.7ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.2%, 0.2%, 0.3%
Round durations (s): 8, 8, 8, 8, 8 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 38s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
