A/B `micro`: A=`WP-136-before` B=`WP-136-extract`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b1/d20/L5 | call | 908.55us | 909.04us | 1.044 | [0.913, 1.194] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 44.99ms | 45.34ms | 0.945 | [0.868, 1.027] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 212.99us | 210.55us | 1.017 | [0.979, 1.056] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 3.78ms | 3.78ms | 0.985 | [0.954, 1.017] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 2.00ms | 1.98ms | 1.006 | [0.992, 1.021] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 281.66us | 1.89ms | 0.533 | [0.122, 2.329] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 833.26us | 833.40us | 1.008 | [0.988, 1.028] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 5.54ms | 7.50ms | 0.831 | [0.469, 1.473] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 59.95ms | 61.38ms | 0.939 | [0.804, 1.097] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 4.41us | 1.12us | 3.866 | [2.650, 5.640] | faster |
| micro/node_storage/lookup_hit/d2L20 | call | 2.25us | 719.2ns | 3.144 | [3.051, 3.240] | faster |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 11.09ms | 12.65ms | 0.856 | [0.634, 1.155] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 2.37ms | 1.63ms | 1.387 | [0.858, 2.242] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 55.88ms | 51.72ms | 1.094 | [1.000, 1.198] | faster |
| micro/node_storage/cold/equi/d2L20 | call | 10.35ms | 9.95ms | 1.079 | [0.379, 3.072] | ~ (noise) |

Sum of medians (call, common cases): A = 198.19ms, B = 199.79ms, saved = -1602865.4ns (0.992x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.2%
Round durations (s): 9, 9, 10, 10, 10 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 47s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
