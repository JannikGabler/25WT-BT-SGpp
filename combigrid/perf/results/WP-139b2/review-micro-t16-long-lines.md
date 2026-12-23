A/B `micro`: A=`WP-139b2-before` B=`WP-139b2-after2`, 16 thread(s), 14 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20 | call | 49.83ms | 50.84ms | 0.964 | [0.899, 1.033] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 6.32ms | 6.71ms | 0.977 | [0.775, 1.231] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 51.49ms | 51.45ms | 0.982 | [0.893, 1.080] | ~ (noise) |

Sum of medians (call, common cases): A = 107.64ms, B = 109.01ms, saved = -1362886.7ns (0.987x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.3%, 0.1%, 0.1%, 0.2%, 0.3%, 0.1%, 0.2%, 0.2%, 0.2%, 0.2%, 0.1%
Round durations (s): 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 24s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
