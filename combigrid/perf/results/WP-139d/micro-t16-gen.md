A/B `micro`: A=`WP-139d-before` B=`WP-139d-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 2.40ms | 2.10ms | 1.141 | [1.093, 1.190] | faster |
| micro/gen/complete_closure/d6/L12 | call | 98.59us | 68.73us | 1.449 | [1.414, 1.486] | faster |
| micro/gen/sg/cc/b0/d2/L20 | call | 45.07ms | 54.06ms | 0.881 | [0.807, 0.961] | SLOWER |
| micro/gen/sg/cc/b1/d100/L0 | call | 15.83us | 13.23us | 1.185 | [1.156, 1.215] | faster |
| micro/gen/sg/cc/b1/d100/L1 | call | 55.07us | 49.71us | 1.108 | [1.091, 1.125] | faster |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 6.17ms | 2.80ms | 2.200 | [2.146, 2.255] | faster |
| micro/gen/sg_concurrent/cc/b1/d5/L1 | call | 745.30us | 693.74us | 1.081 | [1.072, 1.090] | faster |
| micro/gen/dsg_concurrent/cc/b1/d100/L1 | call | 6.30ms | 2.97ms | 2.047 | [1.875, 2.235] | faster |
| micro/gen/dsg/cc/b1/d100/L0 | call | 16.21us | 13.77us | 1.179 | [1.174, 1.183] | faster |
| micro/gen/dsg/cc/b1/d100/L1 | call | 58.86us | 52.66us | 1.111 | [1.088, 1.135] | faster |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 62.95ms | 62.87ms | 1.000 | [0.919, 1.089] | ~ (noise) |

Sum of medians (call, common cases): A = 123.88ms, B = 125.69ms, saved = -1813598.0ns (0.986x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.1%, 0.1%
Round durations (s): 5, 5, 5, 6, 5 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 27s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
