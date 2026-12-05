A/B `micro`: A=`WP-104-before` B=`WP-104-after-v2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 44.79ms | 45.02ms | 1.000 | [0.984, 1.015] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d6/L12 | call | 1.01ms | 1.01ms | 0.998 | [0.993, 1.002] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.18ms | 11.22ms | 0.997 | [0.988, 1.007] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.17ms | 11.24ms | 0.993 | [0.983, 1.004] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.26ms | 68.14ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 102.49us | 103.27us | 0.994 | [0.983, 1.005] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.91ms | 15.82ms | 1.004 | [0.997, 1.010] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.21ms | 9.28ms | 0.990 | [0.981, 0.998] | SLOWER |
| micro/gen/dsg/equi/b0/d3/L16 | call | 121.11us | 121.25us | 0.998 | [0.991, 1.005] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.32ms | 2.32ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.80ms | 2.79ms | 1.000 | [0.987, 1.014] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 167.27ms | 167.51ms | 0.956 | [0.838, 1.091] | ~ (noise) |

Sum of medians (call, common cases): A = 334.15ms, B = 334.59ms, saved = -436663.4ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.4%, 0.4%, 0.3%
Round durations (s): 8, 8, 8, 8, 8 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 38s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
