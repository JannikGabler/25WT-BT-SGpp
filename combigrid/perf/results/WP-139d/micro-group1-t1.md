A/B `micro`: A=`WP-139d-before` B=`WP-139d-g1`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/operator/cc/b1/d10/L5 | call | 43.73ms | 43.74ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 128.33ms | 128.36ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.24ms | 12.23ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 3.23us | 3.20us | 1.008 | [0.991, 1.025] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.24us | 3.20us | 1.013 | [1.000, 1.025] | faster |
| micro/interp/dsg/equi/b0/d2/L1 | call | 5.67us | 5.70us | 0.993 | [0.979, 1.008] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.89ms | 34.88ms | 1.007 | [0.988, 1.028] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.06ms | 3.06ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L1 | call | 54.87us | 54.63us | 1.006 | [0.976, 1.037] | ~ (noise) |
| micro/gen/dsg/cc/b1/d100/L1 | call | 58.20us | 57.32us | 1.013 | [1.010, 1.017] | faster |

Sum of medians (call, common cases): A = 222.36ms, B = 222.41ms, saved = -43601.3ns (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 9, 9, 9, 9, 9 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 44s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
