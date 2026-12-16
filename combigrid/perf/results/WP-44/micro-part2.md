A/B `micro`: A=`WP-44-part1` B=`WP-44-after`, 1 thread(s), 10 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.91ms | 13.87ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.50ms | 7.01ms | 1.070 | [1.063, 1.076] | faster |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 65.36ms | 62.49ms | 1.045 | [1.040, 1.051] | faster |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 126.94us | 121.91us | 1.034 | [1.021, 1.048] | faster |
| micro/dsg/process_delta_tgs/equi/b1/d20/L6/s256 | call | 54.54ms | 53.68ms | 1.016 | [1.008, 1.025] | faster |
| micro/dsg/process_delta_tgs/equi/b1/d15/L7/s128 | call | 90.90ms | 88.64ms | 1.024 | [1.020, 1.029] | faster |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 | call | 267.33ms | 256.10ms | 1.045 | [1.040, 1.049] | faster |
| micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256 | call | 240.36ms | 230.87ms | 1.039 | [1.036, 1.042] | faster |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 125.67ms | 104.48ms | 1.214 | [1.190, 1.240] | faster |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 120.13ms | 91.15ms | 1.314 | [1.270, 1.360] | faster |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 120.91ms | 91.13ms | 1.332 | [1.277, 1.389] | faster |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.83ms | 30.11ms | 1.024 | [1.012, 1.036] | faster |

Sum of medians (call, common cases): A = 1.138s, B = 1.030s, saved = 107.91ms (1.105x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 1.0%, 1.0%, 0.5%, 0.4%, 0.4%, 0.4%, 0.5%, 0.5%, 0.4%
Round durations (s): 11, 11, 11, 11, 11, 11, 11, 11, 11, 11 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 113s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
