A/B `micro`: A=`WP-136-before` B=`WP-136-extract`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 7.23ms | 7.20ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 375.89us | 375.44us | 1.000 | [0.994, 1.006] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.68ms | 3.67ms | 1.002 | [0.992, 1.011] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 3.66ms | 3.67ms | 0.997 | [0.990, 1.003] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.08ms | 68.28ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 198.28us | 197.23us | 1.008 | [1.000, 1.015] | faster |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.58ms | 16.51ms | 1.008 | [0.991, 1.026] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.81ms | 9.79ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 867.39us | 868.48us | 0.997 | [0.990, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.42ms | 1.44ms | 0.994 | [0.988, 0.999] | SLOWER |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.80ms | 2.82ms | 0.994 | [0.983, 1.006] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 167.97ms | 168.09ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.64ms | 9.66ms | 1.001 | [0.994, 1.007] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 9.61ms | 9.68ms | 0.992 | [0.984, 1.000] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 3.96ms | 3.96ms | 1.003 | [0.992, 1.014] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.48ms | 10.55ms | 0.996 | [0.984, 1.008] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.49ms | 12.40ms | 1.007 | [0.998, 1.015] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.39ms | 30.26ms | 1.006 | [0.992, 1.020] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 52.02ms | 51.99ms | 0.997 | [0.991, 1.003] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 3.62us | 983.2ns | 3.709 | [3.637, 3.783] | faster |
| micro/node_storage/lookup_hit/d2L20 | call | 2.03us | 679.8ns | 3.066 | [2.837, 3.314] | faster |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 1.33ms | 244.66us | 5.201 | [4.564, 5.927] | faster |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 541.57us | 26.59us | 20.390 | [20.211, 20.571] | faster |

Sum of medians (call, common cases): A = 413.16ms, B = 411.68ms, saved = 1.48ms (1.004x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.2%, 0.1%, 0.2%
Round durations (s): 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 69s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
