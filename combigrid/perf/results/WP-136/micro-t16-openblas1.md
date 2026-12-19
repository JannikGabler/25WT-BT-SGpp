A/B `micro`: A=`WP-136-before` B=`WP-136-extract`, 16 thread(s), 10 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d5/L10 | call | 212.59us | 210.92us | 1.000 | [0.983, 1.019] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 3.80ms | 3.79ms | 1.000 | [0.988, 1.011] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 1.99ms | 1.99ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 146.80us | 147.15us | 1.001 | [0.987, 1.016] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 836.36us | 833.31us | 1.002 | [0.987, 1.017] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 6.05ms | 6.48ms | 1.011 | [0.677, 1.508] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 11.26ms | 12.22ms | 0.917 | [0.885, 0.950] | SLOWER |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 2.19ms | 1.52ms | 1.403 | [1.358, 1.450] | faster |
| micro/node_storage/cold/cc/d2L20 | call | 51.11ms | 52.05ms | 0.954 | [0.824, 1.105] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 6.04ms | 5.45ms | 1.083 | [0.788, 1.488] | ~ (noise) |

Sum of medians (call, common cases): A = 83.63ms, B = 84.70ms, saved = -1071434.4ns (0.987x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 5, 5, 5, 5, 5, 5, 5, 5, 5, 5 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 50s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
