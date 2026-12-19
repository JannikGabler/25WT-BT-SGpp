A/B `micro`: A=`WP-136-extract` B=`WP-136-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/node_storage/lookup_hit/d20L6 | call | 983.1ns | 947.2ns | 1.021 | [0.991, 1.051] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 672.0ns | 679.0ns | 0.987 | [0.960, 1.015] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 249.33us | 249.48us | 1.005 | [0.814, 1.241] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 26.60us | 26.77us | 0.994 | [0.987, 1.000] | ~ (noise) |

Sum of medians (call, common cases): A = 277.59us, B = 277.88us, saved = -291.8ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.3%, 0.2%, 0.2%
Round durations (s): 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 9s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
