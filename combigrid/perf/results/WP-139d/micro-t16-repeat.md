A/B `micro`: A=`WP-139d-before` B=`WP-139d-after`, 16 thread(s), 12 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/operator/equi/b0/d2/L16 | call | 11.86ms | 12.13ms | 0.982 | [0.976, 0.988] | SLOWER |
| micro/quad/operator/cc/b2/d2/L16 | call | 10.78ms | 10.91ms | 0.989 | [0.979, 0.999] | SLOWER |
| micro/quad/operator/cc/b0/d3/L8 | call | 388.21us | 394.91us | 0.994 | [0.963, 1.027] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 37.33us | 40.10us | 0.941 | [0.909, 0.974] | SLOWER |
| micro/gen/sg/cc/b0/d2/L20 | call | 49.80ms | 45.70ms | 1.050 | [0.977, 1.129] | ~ (noise) |

Sum of medians (call, common cases): A = 72.87ms, B = 69.18ms, saved = 3.69ms (1.053x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 32s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
