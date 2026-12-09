A/B `micro`: A=`WP-105-before` B=`WP-105-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 44.90ms | 44.86ms | 1.002 | [0.989, 1.016] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d6/L12 | call | 1.03ms | 1.02ms | 1.014 | [1.010, 1.018] | faster |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 12.04ms | 12.04ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 12.06ms | 12.00ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.33ms | 68.32ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 271.10us | 268.53us | 1.009 | [0.998, 1.021] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 19.76ms | 19.72ms | 1.035 | [0.941, 1.139] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 11.55ms | 11.52ms | 1.001 | [0.992, 1.009] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 138.80us | 138.85us | 1.002 | [0.994, 1.009] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.53ms | 2.52ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.78ms | 2.81ms | 0.986 | [0.968, 1.005] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 165.05ms | 164.61ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 16.35ms | 16.23ms | 1.007 | [1.000, 1.015] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 17.94ms | 17.87ms | 0.998 | [0.984, 1.013] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 11.53ms | 11.52ms | 1.039 | [0.917, 1.177] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 11.38ms | 11.21ms | 1.006 | [0.999, 1.013] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 13.39ms | 13.40ms | 1.000 | [0.996, 1.005] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 27.70ms | 27.67ms | 1.006 | [0.994, 1.018] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 48.15ms | 48.50ms | 1.001 | [0.988, 1.014] | ~ (noise) |

Sum of medians (call, common cases): A = 486.87ms, B = 486.23ms, saved = 645.52us (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 12, 12, 12, 12, 12 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 61s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
