A/B `micro`: A=`WP-113-before` B=`WP-113-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.16ms | 45.27ms | 0.999 | [0.989, 1.009] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d6/L12 | call | 1.01ms | 1.01ms | 1.000 | [0.993, 1.006] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.22ms | 11.27ms | 1.001 | [0.985, 1.016] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.22ms | 11.21ms | 1.001 | [0.990, 1.012] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.18ms | 68.13ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 102.40us | 103.09us | 0.995 | [0.986, 1.004] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.86ms | 15.91ms | 1.001 | [0.989, 1.013] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.22ms | 9.21ms | 1.001 | [0.994, 1.009] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 121.21us | 121.75us | 0.997 | [0.987, 1.008] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.31ms | 2.31ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.79ms | 2.82ms | 0.998 | [0.982, 1.014] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 168.26ms | 167.67ms | 1.003 | [0.996, 1.009] | ~ (noise) |

Sum of medians (call, common cases): A = 335.47ms, B = 335.03ms, saved = 436.58us (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 8, 8, 8, 8, 8 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 38s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
