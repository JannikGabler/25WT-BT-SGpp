A/B `micro`: A=`WP-117-before` B=`WP-117-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 9.22ms | 9.26ms | 0.991 | [0.981, 1.001] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 9.20ms | 9.25ms | 0.995 | [0.991, 0.999] | SLOWER |
| micro/gen/sg/cc/b0/d2/L20 | call | 51.12ms | 48.25ms | 1.042 | [0.849, 1.280] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 1.51ms | 1.78ms | 0.518 | [0.239, 1.120] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 3.90ms | 4.28ms | 0.908 | [0.879, 0.938] | SLOWER |
| micro/gen/dsg/equi/b1/d15/L7 | call | 2.17ms | 2.34ms | 0.926 | [0.890, 0.963] | SLOWER |
| micro/gen/dsg/equi/b0/d3/L16 | call | 835.97us | 1.85ms | 0.951 | [0.436, 2.071] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.79ms | 1.84ms | 1.190 | [0.902, 1.569] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 5.74ms | 5.12ms | 1.269 | [0.637, 2.528] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 65.14ms | 60.58ms | 1.065 | [0.890, 1.274] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 6.97ms | 7.17ms | 0.972 | [0.966, 0.977] | SLOWER |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 7.27ms | 7.96ms | 0.916 | [0.903, 0.930] | SLOWER |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 3.55ms | 4.02ms | 0.890 | [0.872, 0.909] | SLOWER |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 2.59ms | 5.55ms | 0.469 | [0.445, 0.494] | SLOWER |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 5.63ms | 4.95ms | 1.137 | [1.119, 1.156] | faster |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 2.57ms | 24.55ms | 0.107 | [0.101, 0.113] | SLOWER |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 5.62ms | 38.37ms | 0.147 | [0.143, 0.150] | SLOWER |

Sum of medians (call, common cases): A = 184.84ms, B = 237.12ms, saved = -52275290.1ns (0.780x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 12, 12, 12, 12, 12 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 60s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
