A/B `micro`: A=`WP-139d-before` B=`WP-139d-g1`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interplin/sg/equi/b1/d10/L5 | call | 609.86ms | 609.76ms | 1.003 | [0.995, 1.011] | ~ (noise) |
| micro/interplin/sg/equi/b1/d5/L8 | call | 3.77ms | 3.78ms | 0.998 | [0.986, 1.010] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 9.08us | 9.09us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.92us | 4.95us | 0.993 | [0.976, 1.010] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 88.11ms | 88.27ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 704.56us | 704.14us | 1.000 | [0.995, 1.006] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.67us | 7.60us | 1.026 | [0.978, 1.076] | ~ (noise) |

Sum of medians (call, common cases): A = 702.46ms, B = 702.54ms, saved = -75101.1ns (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.3%, 0.3%
Round durations (s): 11, 11, 11, 11, 11 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 54s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
