A/B `micro`: A=`WP-139d-before` B=`WP-139d-g2`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/operator/cc/b1/d10/L5 | call | 4.71ms | 4.71ms | 1.005 | [0.989, 1.020] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 1.29ms | 1.29ms | 1.007 | [0.989, 1.025] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 5.28us | 5.25us | 0.990 | [0.896, 1.094] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 5.21us | 5.21us | 1.017 | [0.935, 1.106] | ~ (noise) |
| micro/gen/complete_closure/d20/L6 | call | 2.42ms | 2.14ms | 1.130 | [1.106, 1.155] | faster |
| micro/gen/complete_closure/d6/L12 | call | 98.63us | 69.37us | 1.400 | [1.349, 1.452] | faster |
| micro/gen/sg/cc/b1/d100/L0 | call | 15.81us | 13.57us | 1.172 | [1.141, 1.205] | faster |
| micro/gen/sg/cc/b1/d100/L1 | call | 55.21us | 49.70us | 1.110 | [1.103, 1.118] | faster |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 6.12ms | 2.87ms | 2.077 | [1.956, 2.206] | faster |
| micro/gen/sg_concurrent/cc/b1/d5/L1 | call | 752.02us | 700.07us | 1.069 | [1.033, 1.105] | faster |
| micro/gen/dsg_concurrent/cc/b1/d100/L1 | call | 6.30ms | 3.03ms | 2.066 | [2.027, 2.105] | faster |
| micro/gen/dsg/cc/b1/d100/L0 | call | 16.26us | 14.07us | 1.158 | [1.150, 1.166] | faster |
| micro/gen/dsg/cc/b1/d100/L1 | call | 58.52us | 53.31us | 1.099 | [1.095, 1.104] | faster |

Sum of medians (call, common cases): A = 21.85ms, B = 14.95ms, saved = 6.90ms (1.461x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.0%, 0.1%
Round durations (s): 5, 5, 5, 5, 5 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 27s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
