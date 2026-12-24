A/B `micro`: A=`WP-139d-before` B=`WP-139d-proto`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/operator/cc/b1/d10/L5 | call | 4.71ms | 4.69ms | 0.994 | [0.969, 1.019] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 5.28us | 5.12us | 1.032 | [0.998, 1.066] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L2 | call | 10.46us | 10.36us | 1.003 | [0.971, 1.036] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 5.17us | 5.04us | 1.025 | [1.017, 1.032] | faster |
| micro/interp/sg/cc/b0/d3/L2 | call | 10.41us | 10.25us | 1.010 | [0.983, 1.037] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 6.78us | 6.66us | 1.020 | [0.992, 1.048] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L0 | call | 15.73us | 13.87us | 1.132 | [1.123, 1.141] | faster |
| micro/gen/sg/cc/b1/d100/L1 | call | 55.13us | 52.87us | 1.038 | [1.027, 1.049] | faster |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 6.13ms | 3.05ms | 2.021 | [1.989, 2.053] | faster |
| micro/gen/dsg_concurrent/cc/b1/d100/L1 | call | 6.28ms | 3.23ms | 1.944 | [1.921, 1.966] | faster |
| micro/gen/dsg/cc/b1/d100/L0 | call | 16.33us | 14.41us | 1.134 | [1.121, 1.148] | faster |
| micro/gen/dsg/cc/b1/d100/L1 | call | 58.50us | 56.88us | 1.028 | [1.015, 1.042] | faster |

Sum of medians (call, common cases): A = 17.31ms, B = 11.14ms, saved = 6.17ms (1.554x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 10, 10, 10, 10, 10 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 50s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
