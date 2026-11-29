A/B `micro`: A=`WP-92-after` B=`WP-92-final`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.25ms | 45.55ms | 0.993 | [0.987, 0.999] | SLOWER |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.31ms | 11.20ms | 1.010 | [0.988, 1.032] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.20ms | 11.31ms | 0.987 | [0.971, 1.004] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 98.83ms | 98.59ms | 1.003 | [0.999, 1.006] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 102.44us | 102.99us | 0.994 | [0.985, 1.002] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.98ms | 15.79ms | 1.013 | [1.007, 1.020] | faster |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.33ms | 9.19ms | 1.014 | [1.009, 1.019] | faster |
| micro/gen/dsg/equi/b0/d3/L16 | call | 831.70us | 831.69us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.28ms | 2.29ms | 0.996 | [0.991, 1.001] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 31.38ms | 31.46ms | 0.996 | [0.990, 1.003] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 168.51ms | 167.52ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 3.50us | 3.49us | 1.000 | [0.973, 1.027] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 2.02us | 2.02us | 0.984 | [0.903, 1.072] | ~ (noise) |

Sum of medians (call, common cases): A = 395.00ms, B = 393.84ms, saved = 1.17ms (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.3%, 0.3%, 0.3%, 0.2%
Round durations (s): 9, 9, 9, 8, 8 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 43s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
