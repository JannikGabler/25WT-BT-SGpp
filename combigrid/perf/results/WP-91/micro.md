A/B `micro`: A=`WP-91-before` B=`WP-91-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.03ms | 45.09ms | 1.003 | [0.996, 1.011] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.90ms | 11.84ms | 1.006 | [0.997, 1.016] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.98ms | 11.91ms | 1.002 | [0.991, 1.013] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 137.63ms | 138.19ms | 0.997 | [0.993, 1.000] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 116.54us | 117.90us | 0.991 | [0.986, 0.995] | SLOWER |
| micro/gen/dsg/equi/b1/d20/L6 | call | 18.82ms | 18.83ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 10.87ms | 10.85ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 1.79ms | 1.83ms | 0.980 | [0.974, 0.986] | SLOWER |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.42ms | 2.41ms | 1.004 | [0.996, 1.012] | ~ (noise) |

Sum of medians (call, common cases): A = 240.56ms, B = 241.05ms, saved = -493350.3ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.3%, 0.2%
Round durations (s): 6, 6, 5, 5, 6 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 28s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
