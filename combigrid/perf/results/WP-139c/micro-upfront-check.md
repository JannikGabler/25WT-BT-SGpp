A/B `micro`: A=`WP-139c-before` B=`WP-139c-after2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b0/d3/L16 | call | 872.33us | 178.08us | 4.892 | [4.863, 4.921] | faster |
| micro/gen/dsg/cc/b1/d100/L0 | call | 14.51us | 16.18us | 0.896 | [0.893, 0.900] | SLOWER |
| micro/gen/dsg/cc/b1/d100/L1 | call | 55.83us | 58.26us | 0.958 | [0.954, 0.961] | SLOWER |
| micro/gen/dsg/equi/b0/d2/L20 | call | 1.36ms | 1.80ms | 0.756 | [0.745, 0.767] | SLOWER |
| micro/gen/dsg/cc/b0/d2/L20 | call | 34.54ms | 35.06ms | 0.985 | [0.981, 0.989] | SLOWER |

Sum of medians (call, common cases): A = 36.84ms, B = 37.12ms, saved = -278589.6ns (0.992x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.1%, 0.3%
Round durations (s): 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 12s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
